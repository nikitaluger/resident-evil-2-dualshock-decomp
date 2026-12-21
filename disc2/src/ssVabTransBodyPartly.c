/* identical to func_80085BE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void spuSetTransferMode(s32);
void spuSetTransferBusy(s32);
s32 spuSetSpuAddr(s32);
u32 spuTransferToSpu(s32, u32);
extern u32 gSpuVabRemain;
extern s16 gSpuVabCurId;
extern u8 gVabLoadState[];
extern s32 gVabSize[];
extern s32 gVabSpuAddr[];

/* Transfers part of a VAB (sound bank) from main RAM to SPU memory.
 * arg0 is the destination address in SPU memory, arg1 is the number of bytes
 * to transfer, and arg2 is the VAB ID. Returns the VAB ID when the transfer
 * completes, -2 while more data remains, or -1 on error. */
s32 ssVabTransBodyPartly(s32 arg0, u32 arg1, s32 arg2) {
    s32 id;
    s32 cur;
    u32 remain;
    u32 amt;
    s32 result;
    s32 arg2copy;

    arg2copy = arg2;
    if ((u16)arg2 >= 0x11U) {
        spuSetTransferBusy(0);
        return -1;
    }
    id = (s16)arg2;
    if (gVabLoadState[id] != 2) {
        spuSetTransferBusy(0);
        return -1;
    }
    if (gSpuVabRemain == 0) {
        gSpuVabCurId = (s16)arg2copy;
        gSpuVabRemain = gVabSize[id];
        spuSetTransferMode(0);
        spuSetSpuAddr(gVabSpuAddr[id]);
    }
    cur = gSpuVabCurId;
    if (cur != id) {
        spuSetTransferBusy(0);
        return -1;
    }
    amt = arg1;
    if (gSpuVabRemain < amt) {
        amt = gSpuVabRemain;
    }
    spuSetTransferBusy(1);
    spuTransferToSpu(arg0, amt);
    remain = gSpuVabRemain - amt;
    gSpuVabRemain = remain;
    result = -2;
    if (remain) return result;
        result = cur;
        gSpuVabCurId = -1;
        gSpuVabRemain = 0;
        gVabLoadState[result] = 1;
    
    return result;
}
