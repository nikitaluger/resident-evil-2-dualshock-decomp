/* identical to func_8007940C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_spuAddrShift;
extern s32 *g_spuMemList;

/* Returns 1 if the SPU address lies inside a reserved reverb work-area block of g_spuMemList, otherwise 0. */ s32 spuIsReverbWorkAreaReserved(s32 spuAddr) {
    u32 shiftedAddr;
    u32 blockStart;
    s32 *entry;
    u32 entrySkipMask;
    u32 listEndMask;
    u32 entryAddrMask;

    shiftedAddr = spuAddr << g_spuAddrShift;
    if (g_spuMemList == NULL) {
        return 0;
    }
    entrySkipMask = 0x80000000;
    listEndMask = 0x40000000;
    entryAddrMask = 0x0FFFFFFF;
    entry = g_spuMemList;
    for (;;) {
        blockStart = entry[0];
        if (blockStart & entrySkipMask) {
            entry += 2;
            continue;
        }
        if (blockStart & listEndMask) {
            break;
        }
        blockStart &= entryAddrMask;
        if (blockStart >= shiftedAddr) {
            return 1;
        }
        if (shiftedAddr < blockStart + entry[1]) {
            return 1;
        }
        entry += 2;
    }
    return 0;
}
