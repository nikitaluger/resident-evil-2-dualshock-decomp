/* identical to func_80080164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800CBC88[];
extern s16 D_800CBC96[];
extern s16 D_800CBC9C[];
extern s16 D_800CBC9E[];
extern s16 D_800CBCA0[];
extern s16 D_800CBCA6[];
extern s16 D_800CBCB2[];
extern s32 D_800D7610;
extern s16 D_800DCC02;

s32 func_800835F0(s32 arg0);
s32 func_80083648(s32 arg0);

s32 func_8008011C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 idx;
    s32 idx_b1;

    if (D_800D7610 == 1) {
        return -1;
    }
    D_800D7610 = 1;
    if ((arg0 >= 0) && (arg0 < 0x18)) {
        idx = arg0 * 0x1B;
        if ((D_800CBCA0[idx] == arg1) &&
            (D_800CBC9C[idx] == arg2) &&
            (D_800CBC9E[idx] == arg3) &&
            (D_800CBC96[idx] == (s16)arg4) &&
            (D_800CBC88[idx] == 0xFF)) {
            func_800835F0((u8) arg0);
        } else {
            D_800DCC02 = arg0;
            func_80083648(0);
        }
        idx_b1 = arg0 * 0x1B;
        D_800CBCB2[idx_b1] = 0;
        D_800CBCA6[idx_b1] = 0;
        D_800D7610 = 0;
        return 0;
    }
    D_800D7610 = 0;
    return -1;
}
