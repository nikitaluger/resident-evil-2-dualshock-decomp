/* identical to func_80084DA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D51E0[];
extern s32 D_800D5228[];
extern s32 D_800D5270[];
extern s16 D_800D761C;
extern s32 D_800D77F0;
extern s32 D_800D7800;
extern s32 D_800D7804;
extern s8 D_800DCBE9;
extern s8 D_800DCBEE;
extern s8 D_800DCBEF;
extern u8 D_800DCC20[];

s32 func_80084D60(s32 arg0, s16 arg1) {
    s32 a;
    s32 b;
    s32 c;
    s8 x;
    s8 y;

    x = arg0;
    y = arg1;
    if ((u32)(arg0 & 0xFFFF) < 0x10) {
        arg0 = (s16)arg0;
        if (D_800DCC20[arg0] != 1) {
            return -1;
        }
        if ((s16)arg1 < D_800D761C) {
            goto repair_exit;
        }
    }
    return -1;
repair_exit:
    a = D_800D5228[arg0];
            b = D_800D51E0[arg0];
            D_800DCBE9 = x;
            c = D_800D5270[arg0];
            (&D_800DCBEF)[-1] = y;
            D_800DCBEF = *(s32 *)(((s16)arg1 << 4) + b + 8);
            D_800D7800 = a;
            D_800D77F0 = b;
            D_800D7804 = c;
            return 0;
}
