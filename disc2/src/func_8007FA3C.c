/* identical to func_8007FA84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80084D60(s16 arg0, s16 arg1);
extern u8 D_800DCC20[];
extern u8 *D_800D77F0;

s32 func_8007FA3C(s16 arg0, s16 arg1, u8 *arg2) {
    s32 temp_s0;

    if (D_800DCC20[arg0] == 1) {
        func_80084D60(arg0, arg1);
        temp_s0 = arg1 * 0x10;
        arg2[0] = *(u8 *)(temp_s0 + (s32)D_800D77F0);
        arg2[1] = *(u8 *)(temp_s0 + (s32)D_800D77F0 + 1);
        arg2[2] = *(u8 *)(temp_s0 + (s32)D_800D77F0 + 2);
        arg2[3] = *(u8 *)(temp_s0 + (s32)D_800D77F0 + 3);
        arg2[4] = *(u8 *)(temp_s0 + (s32)D_800D77F0 + 4);
        *(u16 *)(arg2 + 6) = *(u16 *)(temp_s0 + (s32)D_800D77F0 + 6);
        return 0;
    }
    return -1;
}
