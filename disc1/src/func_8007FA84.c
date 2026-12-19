s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 gSvVabUsed[];
extern u8 *gSvProgAtr;

s32 func_8007FA84(s16 arg0, s16 arg1, u8 *arg2) {
    s32 temp_s0;

    if (gSvVabUsed[arg0] == 1) {
        svmVSetUp(arg0, arg1);
        temp_s0 = arg1 * 0x10;
        arg2[0] = *(u8 *)(temp_s0 + (s32)gSvProgAtr);
        arg2[1] = *(u8 *)(temp_s0 + (s32)gSvProgAtr + 1);
        arg2[2] = *(u8 *)(temp_s0 + (s32)gSvProgAtr + 2);
        arg2[3] = *(u8 *)(temp_s0 + (s32)gSvProgAtr + 3);
        arg2[4] = *(u8 *)(temp_s0 + (s32)gSvProgAtr + 4);
        *(u16 *)(arg2 + 6) = *(u16 *)(temp_s0 + (s32)gSvProgAtr + 6);
        return 0;
    }
    return -1;
}
