void SpuSetTransferMode(s32);
void spuSetInTransfer(s32);
s32 func_80085B8C(s32);
u32 func_80085D44(s32, u32);
extern u32 D_800ABBC4;
extern s16 D_800ABBC8;
extern u8 gSvVabUsed[];
extern s32 D_800EADA0[];
extern s32 D_800EADF0[];

s32 func_80085BE4(s32 arg0, u32 arg1, s32 arg2) {
    s32 id;
    s32 cur;
    u32 remain;
    u32 amt;
    s32 result;
    s32 arg2copy;

    arg2copy = arg2;
    if ((u16)arg2 >= 0x11U) {
        spuSetInTransfer(0);
        return -1;
    }
    id = (s16)arg2;
    if (gSvVabUsed[id] != 2) {
        spuSetInTransfer(0);
        return -1;
    }
    if (D_800ABBC4 == 0) {
        D_800ABBC8 = (s16)arg2copy;
        D_800ABBC4 = D_800EADA0[id];
        SpuSetTransferMode(0);
        func_80085B8C(D_800EADF0[id]);
    }
    cur = D_800ABBC8;
    if (cur != id) {
        spuSetInTransfer(0);
        return -1;
    }
    amt = arg1;
    if (D_800ABBC4 < amt) {
        amt = D_800ABBC4;
    }
    spuSetInTransfer(1);
    func_80085D44(arg0, amt);
    remain = D_800ABBC4 - amt;
    D_800ABBC4 = remain;
    result = -2;
    if (remain) return result;
        result = cur;
        D_800ABBC8 = -1;
        D_800ABBC4 = 0;
        gSvVabUsed[result] = 1;
    
    return result;
}
