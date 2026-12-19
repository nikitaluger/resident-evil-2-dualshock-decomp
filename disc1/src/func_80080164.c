extern s16 gSpuVoices[];
extern s16 D_800CBCDE[];
extern s16 D_800CBCE4[];
extern s16 D_800CBCE6[];
extern s16 D_800CBCE8[];
extern s16 D_800CBCEE[];
extern s16 D_800CBCFA[];
extern s32 D_800D7658;
extern s16 gSvCurVoice;

s32 func_80083638(s32 arg0);
s32 func_80083690(s32 arg0);

s32 func_80080164(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 idx;
    s32 idx_b1;

    if (D_800D7658 == 1) {
        return -1;
    }
    D_800D7658 = 1;
    if ((arg0 >= 0) && (arg0 < 0x18)) {
        idx = arg0 * 0x1B;
        if ((D_800CBCE8[idx] == arg1) &&
            (D_800CBCE4[idx] == arg2) &&
            (D_800CBCE6[idx] == arg3) &&
            (D_800CBCDE[idx] == (s16)arg4) &&
            (gSpuVoices[idx] == 0xFF)) {
            func_80083638((u8) arg0);
        } else {
            gSvCurVoice = arg0;
            func_80083690(0);
        }
        idx_b1 = arg0 * 0x1B;
        D_800CBCFA[idx_b1] = 0;
        D_800CBCEE[idx_b1] = 0;
        D_800D7658 = 0;
        return 0;
    }
    D_800D7658 = 0;
    return -1;
}
