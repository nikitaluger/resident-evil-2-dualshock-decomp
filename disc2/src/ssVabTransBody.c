/* identical to func_80085A6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gVabLoadState[];
extern s32 gVabSpuAddr[];
extern s32 gVabSize[];
void spuSetTransferMode(s32 arg0);
s32 spuSetSpuAddr(s32 arg0);
s32 spuWriteBlock(s32 arg0, u32 arg1);
void spuSetTransferBusy(s32 arg0);

/** Transfers a VAB body image to the SPU for the given VAB slot when that slot is ready, then marks the slot as transferred; returns the VAB id on success or -1 on invalid/failure. */
s16 ssVabTransBody(s32 vabBody, s16 vabId) {
    s32 idx;
    s32 spuAddr;

    if ((vabId >= 0) && (vabId < 0x11)) {
        if (gVabLoadState[vabId] == 2) {
            idx = vabId * 4;
            spuAddr = *(s32 *)((u8 *)gVabSpuAddr + idx);
            spuSetTransferMode(0);
            spuSetSpuAddr(spuAddr);
            spuWriteBlock(vabBody, *(s32 *)((u8 *)gVabSize + idx));
            gVabLoadState[vabId] = 1;
            return vabId;
        }
    }
    spuSetTransferBusy(0);
    return -1;
}
