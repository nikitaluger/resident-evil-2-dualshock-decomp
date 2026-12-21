extern s32 gClearOTagFmt;
extern void (*gGpuPrintf)(s32 *fmt, s32 *ot, s32 count);
extern u8 gDebugPrintLevel;
extern s32 gOtTerminator;

/**
 * Builds a forward-linked ordering table of `count` entries: each entry's tag
 * points at the next entry (keeping its length byte), and the last entry is
 * terminated. When the GPU debug level is high enough the call is printed.
 * Returns the last entry.
 */
s32 *clearOTag(s32 *ot, s32 count) {
    s32 *nextTag;

    if (gDebugPrintLevel >= 2) {
        gGpuPrintf(&gClearOTagFmt, ot, count);
    }
    count -= 1;
    if (count != 0) {
        do {
            count -= 1;
            nextTag = (s32 *)((s8 *)ot + 4);
            *(s8 *)((u8 *)ot + 3) = 0;
            { s32 old; s32 masked; masked = (s32)nextTag & 0xFFFFFF; old = *ot & 0xFF000000; old |= masked; *ot = old; }
            ot = nextTag;
        } while (count != 0);
    }
    *ot = (s32)&gOtTerminator & 0xFFFFFF;
    return ot;
}
