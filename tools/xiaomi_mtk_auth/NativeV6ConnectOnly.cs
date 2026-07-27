using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Threading;

namespace XiaomiMtkAuth
{
    /*
     * Run only the native V6 startup/session/BROM-connect/auth chain.
     * This host deliberately does not import or call enter_mode or execute_command.
     */
    public static class NativeV6ConnectOnly
    {
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        private delegate int SlaChallengeCallback(
            IntPtr userArgument,
            IntPtr challenge,
            UInt32 challengeLength,
            out IntPtr response,
            out UInt32 responseLength);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        private delegate int SlaChallengeEndCallback(
            IntPtr userArgument,
            IntPtr response);

        [StructLayout(LayoutKind.Sequential, Pack = 4)]
        private struct TransferCallbacks
        {
            public IntPtr cancelArgument;
            public IntPtr cancelCallback;
            public IntPtr progressCallback;
            public IntPtr slaChallenge;
            public IntPtr slaChallengeEnd;
            public IntPtr slaChallengeArgument;
            public IntPtr slaChallengeEndArgument;
            public IntPtr reserved7;
            public IntPtr reserved8;
            public IntPtr reserved9;
        }

        [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        private static extern bool SetDllDirectory(string pathName);

        [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        private static extern UInt32 QueryDosDevice(
            string deviceName,
            StringBuilder targetPath,
            Int32 maximumLength);

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
        private static extern int flashtool_startup(string logPath);

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern void flashtool_cleanup();

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr flashtool_create_session();

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern int flashtool_destroy_session(IntPtr session);

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
        private static extern int flashtool_connect_device(
            IntPtr session,
            string symbolicLink,
            string baudRate,
            string authFile,
            string certFile,
            ref TransferCallbacks callbacks);

        [DllImport("flash.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr flashtool_get_last_error_msg(IntPtr session);

        [DllImport(
            "SLA_Challenge1.dll",
            EntryPoint = "DA_SLA_Challenge",
            CallingConvention = CallingConvention.Cdecl)]
        private static extern void DA_SLA_Challenge(
            IntPtr userArgument,
            IntPtr challenge,
            UInt32 challengeLength,
            out IntPtr response,
            out UInt32 responseLength);

        [DllImport(
            "SLA_Challenge1.dll",
            EntryPoint = "DA_SLA_Challenge_END",
            CallingConvention = CallingConvention.Cdecl)]
        private static extern int DA_SLA_Challenge_END(
            IntPtr userArgument,
            IntPtr response);

        private static readonly object CaptureLock = new object();
        private static readonly SlaChallengeCallback ChallengeDelegate = BridgeChallenge;
        private static readonly SlaChallengeEndCallback EndDelegate = BridgeChallengeEnd;
        private static string outputDirectory;
        private static string artifactPrefix;
        private static byte[] capturedChallenge;
        private static byte[] capturedResponse;
        private static string callbackError;

        public static int Run(
            string packDirectory,
            string comPort,
            string authFile,
            string outputPath,
            int portWaitSeconds)
        {
            if (IntPtr.Size != 4)
            {
                throw new PlatformNotSupportedException(
                    "NativeV6ConnectOnly must run inside a 32-bit process.");
            }
            if (portWaitSeconds < 1)
            {
                throw new ArgumentOutOfRangeException(
                    "portWaitSeconds", "Port wait time must be positive.");
            }

            packDirectory = Path.GetFullPath(packDirectory);
            authFile = Path.GetFullPath(authFile);
            outputDirectory = Path.GetFullPath(outputPath);
            Directory.CreateDirectory(outputDirectory);
            Directory.CreateDirectory(Path.Combine(outputDirectory, "v6-native-log"));
            artifactPrefix = DateTime.Now.ToString("mm-HH-dd-MM-yyyy-ss");
            capturedChallenge = null;
            capturedResponse = null;
            callbackError = null;

            if (!File.Exists(Path.Combine(packDirectory, "flash.dll")))
            {
                throw new FileNotFoundException("flash.dll not found", packDirectory);
            }
            if (!File.Exists(Path.Combine(packDirectory, "SLA_Challenge1.dll")))
            {
                throw new FileNotFoundException("SLA_Challenge1.dll not found", packDirectory);
            }
            if (!File.Exists(authFile))
            {
                throw new FileNotFoundException("BROM auth file not found", authFile);
            }

            Directory.SetCurrentDirectory(packDirectory);
            if (!SetDllDirectory(packDirectory))
            {
                throw new InvalidOperationException(
                    "SetDllDirectory failed with Win32 error " + Marshal.GetLastWin32Error());
            }

            IntPtr session = IntPtr.Zero;
            bool started = false;
            int connectResult = -1;
            string lastError = String.Empty;

            TransferCallbacks callbacks = new TransferCallbacks();
            callbacks.slaChallenge = Marshal.GetFunctionPointerForDelegate(ChallengeDelegate);
            callbacks.slaChallengeEnd = Marshal.GetFunctionPointerForDelegate(EndDelegate);

            try
            {
                int startupResult = flashtool_startup(
                    Path.Combine(outputDirectory, "v6-native-log"));
                if (startupResult < 0)
                {
                    throw new InvalidOperationException(
                        "flashtool_startup failed: " + startupResult);
                }
                started = true;

                session = flashtool_create_session();
                if (session == IntPtr.Zero)
                {
                    throw new InvalidOperationException("flashtool_create_session returned null.");
                }

                string normalizedPort = comPort.StartsWith(
                    "COM://", StringComparison.OrdinalIgnoreCase)
                    ? comPort
                    : "COM://" + comPort;
                string dosPort = normalizedPort.Substring("COM://".Length);

                StringBuilder dosTarget = new StringBuilder(1024);
                UInt32 dosLength = 0;
                int maximumAttempts = checked(portWaitSeconds * 20);
                Console.WriteLine("[v6] Armed for " + dosPort +
                    "; waiting for its DOS device link.");
                for (int attempt = 0;
                    attempt < maximumAttempts && dosLength == 0;
                    attempt++)
                {
                    dosTarget.Length = 0;
                    dosLength = QueryDosDevice(dosPort, dosTarget, dosTarget.Capacity);
                    if (dosLength == 0)
                    {
                        Thread.Sleep(50);
                    }
                }
                if (dosLength == 0)
                {
                    throw new IOException(
                        dosPort + " did not publish a DOS device link within " +
                        portWaitSeconds + " seconds; Win32 error " +
                        Marshal.GetLastWin32Error());
                }

                Console.WriteLine("[v6] Connecting to " + normalizedPort + " at 115200.");
                Console.WriteLine("[v6] DOS device ready: " + dosPort + " -> " + dosTarget);
                Console.WriteLine("[v6] Safety boundary: connect/auth only; no DA or command APIs.");
                connectResult = flashtool_connect_device(
                    session,
                    normalizedPort,
                    "115200",
                    authFile,
                    String.Empty,
                    ref callbacks);

                IntPtr lastErrorPointer = flashtool_get_last_error_msg(session);
                if (lastErrorPointer != IntPtr.Zero)
                {
                    lastError = Marshal.PtrToStringAnsi(lastErrorPointer) ?? String.Empty;
                }
            }
            finally
            {
                if (session != IntPtr.Zero)
                {
                    flashtool_destroy_session(session);
                }
                if (started)
                {
                    flashtool_cleanup();
                }
                WriteMetadata(connectResult, lastError);
            }

            Console.WriteLine("[v6] connect_result=" + connectResult);
            Console.WriteLine("[v6] challenge_length=" +
                (capturedChallenge == null ? 0 : capturedChallenge.Length));
            Console.WriteLine("[v6] response_length=" +
                (capturedResponse == null ? 0 : capturedResponse.Length));
            if (!String.IsNullOrEmpty(lastError))
            {
                Console.WriteLine("[v6] last_error=" + lastError);
            }
            return connectResult < 0 ? 1 : 0;
        }

        private static int BridgeChallenge(
            IntPtr userArgument,
            IntPtr challenge,
            UInt32 challengeLength,
            out IntPtr response,
            out UInt32 responseLength)
        {
            response = IntPtr.Zero;
            responseLength = 0;
            try
            {
                byte[] challengeBytes = new byte[checked((int)challengeLength)];
                Marshal.Copy(challenge, challengeBytes, 0, challengeBytes.Length);
                lock (CaptureLock)
                {
                    capturedChallenge = challengeBytes;
                    File.WriteAllBytes(
                        Path.Combine(outputDirectory, artifactPrefix + "-v6-sla-challenge.bin"),
                        challengeBytes);
                }
                Console.WriteLine("[v6] Native SLA challenge captured, length=" + challengeLength);

                DA_SLA_Challenge(
                    userArgument,
                    challenge,
                    challengeLength,
                    out response,
                    out responseLength);

                if (response != IntPtr.Zero && responseLength > 0)
                {
                    byte[] responseBytes = new byte[checked((int)responseLength)];
                    Marshal.Copy(response, responseBytes, 0, responseBytes.Length);
                    lock (CaptureLock)
                    {
                        capturedResponse = responseBytes;
                        File.WriteAllBytes(
                            Path.Combine(outputDirectory, artifactPrefix + "-v6-sla-response.bin"),
                            responseBytes);
                    }
                    Console.WriteLine("[v6] misignserver response captured, length=" + responseLength);
                    return 0;
                }

                callbackError = "DA_SLA_Challenge returned an empty response.";
                return -1;
            }
            catch (Exception exception)
            {
                callbackError = exception.GetType().Name + ": " + exception.Message;
                response = IntPtr.Zero;
                responseLength = 0;
                return -1;
            }
        }

        private static int BridgeChallengeEnd(IntPtr userArgument, IntPtr response)
        {
            return DA_SLA_Challenge_END(userArgument, response);
        }

        private static void WriteMetadata(int connectResult, string lastError)
        {
            byte[] challenge;
            byte[] response;
            lock (CaptureLock)
            {
                challenge = capturedChallenge;
                response = capturedResponse;
            }

            StringBuilder json = new StringBuilder();
            json.AppendLine("{");
            json.AppendLine("  \"mode\": \"v6-native-connect-auth-only\",");
            json.AppendLine("  \"storage_access\": false,");
            json.AppendLine("  \"da_upload\": false,");
            json.AppendLine("  \"connect_result\": " + connectResult + ",");
            json.AppendLine("  \"challenge_length\": " +
                (challenge == null ? 0 : challenge.Length) + ",");
            json.AppendLine("  \"challenge_sha256\": " + Quote(Hash(challenge)) + ",");
            json.AppendLine("  \"response_length\": " +
                (response == null ? 0 : response.Length) + ",");
            json.AppendLine("  \"response_sha256\": " + Quote(Hash(response)) + ",");
            json.AppendLine("  \"callback_error\": " + Quote(callbackError) + ",");
            json.AppendLine("  \"last_error\": " + Quote(lastError));
            json.AppendLine("}");
            File.WriteAllText(
                Path.Combine(outputDirectory, artifactPrefix + "-v6-connect-auth-only.json"),
                json.ToString(),
                new UTF8Encoding(false));
        }

        private static string Hash(byte[] value)
        {
            if (value == null || value.Length == 0)
            {
                return String.Empty;
            }
            using (SHA256 sha = SHA256.Create())
            {
                byte[] digest = sha.ComputeHash(value);
                StringBuilder text = new StringBuilder(digest.Length * 2);
                foreach (byte item in digest)
                {
                    text.Append(item.ToString("x2"));
                }
                return text.ToString();
            }
        }

        private static string Quote(string value)
        {
            if (value == null)
            {
                value = String.Empty;
            }
            return "\"" + value
                .Replace("\\", "\\\\")
                .Replace("\"", "\\\"")
                .Replace("\r", "\\r")
                .Replace("\n", "\\n") + "\"";
        }
    }
    /* End native V6 connect/auth-only host. */
}
