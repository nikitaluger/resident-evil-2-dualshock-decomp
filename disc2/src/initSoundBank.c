/* identical to func_800852C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gVabLoadState[];
void spuSetTransferBusy(s32 arg0);

s16 initSoundBank(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x11) && (gVabLoadState[arg0] == 2)) {
        spuSetTransferBusy(0);
        gVabLoadState[arg0] = 1;
        return arg0;
    }
    return -1;
}
