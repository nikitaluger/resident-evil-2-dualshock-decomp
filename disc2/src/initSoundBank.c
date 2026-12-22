/* identical to func_800852C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gVabLoadState[];
void spuSetTransferBusy(s32 arg0);

/** Activates a previously loaded VAB sound bank by clearing transfer-busy and marking its slot ready, returning the bank id or -1 on failure. */
s16 initSoundBank(s16 vabId) {
    if ((vabId >= 0 && vabId < 0x11) && (gVabLoadState[vabId] == 2)) {
        spuSetTransferBusy(0);
        gVabLoadState[vabId] = 1;
        return vabId;
    }
    return -1;
}
