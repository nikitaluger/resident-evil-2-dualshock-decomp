/* identical to func_800907F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 sClearOTagFmt;
extern void (*g_gpuDebugPrintf)(s32 *arg0, s32 *arg1, s32 arg2);
extern u8 gDebugLevel;
extern s32 gOtTerminator;

/**
 * Initializes an ordering table as a linked list of n entries and terminates it
 * with the OT terminator. Logs the call when the debug level is high.
 */
s32 *clearOTag(s32 *ot, s32 n) {
    s32 *next;

    if (gDebugLevel >= 2) {
        g_gpuDebugPrintf(&sClearOTagFmt, ot, n);
    }
    n -= 1;
    if (n != 0) {
        do {
            n -= 1;
            next = (s32 *)((s8 *)ot + 4);
            *(s8 *)((u8 *)ot + 3) = 0;
            { s32 old; s32 masked; masked = (s32)next & 0xFFFFFF; old = *ot & 0xFF000000; old |= masked; *ot = old; }
            ot = next;
        } while (n != 0);
    }
    *ot = (s32)&gOtTerminator & 0xFFFFFF;
    return ot;
}
