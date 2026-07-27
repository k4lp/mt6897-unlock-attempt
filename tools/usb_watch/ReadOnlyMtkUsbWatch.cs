using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

internal static class ReadOnlyMtkUsbWatch
{
    private const uint DigcfPresent = 0x00000002;
    private const uint DigcfAllClasses = 0x00000004;
    private const uint SpdrpDeviceDesc = 0x00000000;
    private const uint SpdrpFriendlyName = 0x0000000C;

    [StructLayout(LayoutKind.Sequential)]
    private struct SpDevinfoData
    {
        public int Size;
        public Guid ClassGuid;
        public uint DevInst;
        public IntPtr Reserved;
    }

    [DllImport("setupapi.dll", CharSet = CharSet.Auto, SetLastError = true)]
    private static extern IntPtr SetupDiGetClassDevs(
        IntPtr classGuid,
        string enumerator,
        IntPtr parent,
        uint flags);

    [DllImport("setupapi.dll", SetLastError = true)]
    private static extern bool SetupDiEnumDeviceInfo(
        IntPtr deviceInfoSet,
        uint memberIndex,
        ref SpDevinfoData deviceInfoData);

    [DllImport("setupapi.dll", CharSet = CharSet.Auto, SetLastError = true)]
    private static extern bool SetupDiGetDeviceInstanceId(
        IntPtr deviceInfoSet,
        ref SpDevinfoData deviceInfoData,
        StringBuilder deviceInstanceId,
        int deviceInstanceIdSize,
        out int requiredSize);

    [DllImport("setupapi.dll", CharSet = CharSet.Auto, SetLastError = true)]
    private static extern bool SetupDiGetDeviceRegistryProperty(
        IntPtr deviceInfoSet,
        ref SpDevinfoData deviceInfoData,
        uint property,
        out uint propertyRegDataType,
        byte[] propertyBuffer,
        uint propertyBufferSize,
        out uint requiredSize);

    [DllImport("setupapi.dll", SetLastError = true)]
    private static extern bool SetupDiDestroyDeviceInfoList(IntPtr deviceInfoSet);

    private static Dictionary<string, string> EnumerateTargets()
    {
        var result = new Dictionary<string, string>(StringComparer.OrdinalIgnoreCase);
        IntPtr set = SetupDiGetClassDevs(
            IntPtr.Zero,
            "USB",
            IntPtr.Zero,
            DigcfPresent | DigcfAllClasses);
        if (set == new IntPtr(-1))
            return result;

        try
        {
            for (uint index = 0; ; index++)
            {
                var data = new SpDevinfoData();
                data.Size = Marshal.SizeOf(data);
                if (!SetupDiEnumDeviceInfo(set, index, ref data))
                    break;

                var id = new StringBuilder(1024);
                int needed;
                if (!SetupDiGetDeviceInstanceId(set, ref data, id, id.Capacity, out needed))
                    continue;

                string instanceId = id.ToString();
                if (instanceId.IndexOf("VID_0E8D", StringComparison.OrdinalIgnoreCase) < 0 &&
                    instanceId.IndexOf("VID_2717", StringComparison.OrdinalIgnoreCase) < 0 &&
                    instanceId.IndexOf("VID_18D1", StringComparison.OrdinalIgnoreCase) < 0)
                    continue;

                string name = ReadProperty(set, ref data, SpdrpFriendlyName);
                if (String.IsNullOrEmpty(name))
                    name = ReadProperty(set, ref data, SpdrpDeviceDesc);
                result[instanceId] = name ?? "";
            }
        }
        finally
        {
            SetupDiDestroyDeviceInfoList(set);
        }
        return result;
    }

    private static string ReadProperty(
        IntPtr set,
        ref SpDevinfoData data,
        uint property)
    {
        var buffer = new byte[2048];
        uint type;
        uint needed;
        if (!SetupDiGetDeviceRegistryProperty(
            set,
            ref data,
            property,
            out type,
            buffer,
            (uint)buffer.Length,
            out needed))
            return "";
        return Encoding.Unicode.GetString(buffer).TrimEnd('\0');
    }

    private static void Emit(StreamWriter log, string action, string id, string name)
    {
        string line = String.Format(
            "{0:yyyy-MM-dd HH:mm:ss.fff} {1} {2} | {3}",
            DateTime.Now,
            action,
            id,
            name);
        Console.WriteLine(line);
        Console.Out.Flush();
        log.WriteLine(line);
        log.Flush();
    }

    public static int Main(string[] args)
    {
        string logPath = args.Length > 0
            ? args[0]
            : Path.Combine(Environment.CurrentDirectory, "mtk-usb-readonly.log");
        Directory.CreateDirectory(Path.GetDirectoryName(Path.GetFullPath(logPath)));

        using (var log = new StreamWriter(logPath, true, Encoding.UTF8))
        {
            Console.WriteLine("READ-ONLY USB watcher active. No driver/filter/bind/upload operations.");
            Console.WriteLine("Watching MediaTek/Xiaomi/Android VID values. Press Ctrl+C to stop.");
            Console.Out.Flush();

            var previous = EnumerateTargets();
            foreach (var pair in previous)
                Emit(log, "PRESENT", pair.Key, pair.Value);

            while (true)
            {
                Thread.Sleep(50);
                var current = EnumerateTargets();
                foreach (var pair in current)
                {
                    if (!previous.ContainsKey(pair.Key))
                        Emit(log, "ARRIVE ", pair.Key, pair.Value);
                }
                foreach (var pair in previous)
                {
                    if (!current.ContainsKey(pair.Key))
                        Emit(log, "REMOVE ", pair.Key, pair.Value);
                }
                previous = current;
            }
        }
    }
}
