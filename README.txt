C:\Ghidra -> Contains Ghidra for Reverse Eng and Inspection of stuff.
C:\mtkclient -> mtkclient is also installed. You can edit this as much as you want to make it work.

Always write new findings in an md file. The md file must start with mm-hh-DD-MM-YYYY so that we can see the sequence.

For each Layer of security bypassed, create the folder with the name of that security, and put the files that are working for that, and not working, inside the separate Sub Folders. So that we can have a proper Storage with knowledge.

I will paste files in the root of this project randomly. Its your job to do the needful.

Basically, what happened is, i flashed a bit edited modem partition. And so now, the Little Kernel is panicking, and despite the fastboot screen being visible for like 5-8 seconds, it does not actually get detected.

I have the stock ROM in here, and i want to flash the modem and other partitions, basically, reflash the entire OS with the stock one. But i dont know how.

I will be pasting files/folders into the AAA-NEWFILES folder. Its your job to try stuff and then rearrange them.

I actually dont know whats up and which mode comes up. All i know is that the VOL UP+Down is all that works.

You can clean flash the phone. You can make it such that it has no data left. I just want this phone working thats all.

================================================================================
READ THESE FIRST (do not lose; written so nothing is forgotten)
================================================================================

0) MASTERPROGRESS.md  <<< START HERE EVERY SESSION (current truth)
   - Where we are / what is DONE / where we are STUCK (with sources)
   - Correct notificationUrl + 2FA (verifyPhone) + STS path
   - Where ssecurity / unlock serviceToken live (sessions\passport.json)
   - Resume checklist — do NOT re-brute DAs or re-do SIM if session still valid

1) INSTRUCTIONS_FOR_AI.md
   - MANDATORY standing rules for any AI/agent session
   - Dead ends to never repeat
   - Exact resume pipeline and commands

2) TOMORROW_AI_HANDOFF.md
   - Full cold-start situation (partially outdated: PHASE 1 identity is DONE)
   - Ordered PHASE 0→4 pipeline; prefer MASTERPROGRESS for “where stuck now”

3) HOPE_AND_FULL_STORY.md
   - Full story of how we got from brick to hope
   - Explicit map of EVERY important path

4) INSTRUCTION_2.md
   - Human SIM / unlockApi identity steps (completed once; keep for re-verify)
   - Exact browser/LoginPro steps if passport ssecurity expires

5) tools\xiaomi_mtk_auth\START_HERE.md
   - Short human path for auth scripts

6) AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md
   - Reverse of servers and HTTP requests

BROM wait helper: WAIT_BROM.ps1
Auth package: tools\xiaomi_mtk_auth\
Duchamp DA+PL: tools\duchamp_kit\
Session file: tools\xiaomi_mtk_auth\sessions\passport.json
================================================================================
