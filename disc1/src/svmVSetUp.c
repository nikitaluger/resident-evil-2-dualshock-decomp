extern s32 D_800D5228[];
extern s32 D_800D5270[];
extern s32 D_800D52B8[];
extern s16 D_800D7664;
extern s32 gSvProgAtr;
extern s32 gSvVabHdr;
extern s32 gSvVagAtr;
extern s8 D_800DCC31;
extern s8 D_800DCC36;
extern s8 gSvToneBank;
extern u8 gSvVabUsed[];

s32 svmVSetUp(s32 arg0, s16 arg1) {
    s32 a;
    s32 b;
    s32 c;
    s8 x;
    s8 y;

    x = arg0;
    y = arg1;
    if ((u32)(arg0 & 0xFFFF) < 0x10) {
        arg0 = (s16)arg0;
        if (gSvVabUsed[arg0] != 1) {
            return -1;
        }
        if ((s16)arg1 < D_800D7664) {
            goto repair_exit;
        }
    }
    return -1;
repair_exit:
    a = D_800D5270[arg0];
            b = D_800D5228[arg0];
            D_800DCC31 = x;
            c = D_800D52B8[arg0];
            (&gSvToneBank)[-1] = y;
            gSvToneBank = *(s32 *)(((s16)arg1 << 4) + b + 8);
            gSvVabHdr = a;
            gSvProgAtr = b;
            gSvVagAtr = c;
            return 0;
}
