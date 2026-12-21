/* identical to func_80084EC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gVabLoadState[];
extern u16 gLoadedVabCount;
extern s32 gVabSpuAddr[];
void spuFreeAddr(s32 arg0);

/* Releases a loaded VAB sound-bank slot (0-15): frees its SPU address, marks it unloaded, and decrements the loaded-bank count. */ void releaseVabSlot(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x10) && (gVabLoadState[arg0] == 1)) {
        spuFreeAddr(gVabSpuAddr[arg0]);
        gVabLoadState[arg0] = 0;
        gLoadedVabCount -= 1;
    }
}
