s32 getDebugPrintLevel(void);
s32 biosA0Printf(s32 *arg0, u32 arg1);
extern s32 D_800126C0;
extern s32 D_800126CC;
extern s32 D_800126D8;

s32 func_800932D8(u32 *arg0, u32 *arg1) {
    s32 var_a0;
    u32 temp_v0;

    if (*arg0++ != 0x10) {
        return -1;
    }
    arg1[0] = *arg0++;
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&D_800126C0, 0x10);
    }
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&D_800126CC, arg1[0]);
    }
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&D_800126D8, (u32) arg0);
    }
    if (arg1[0] & 8) {
        var_a0 = *arg0 >> 2;
        arg1[1] = (u32) (arg0 + 1);
        arg1[2] = (u32) (arg0 + 3);
        arg0 += var_a0;
    } else {
        var_a0 = 0;
        arg1[1] = 0;
        arg1[2] = 0;
    }
    temp_v0 = *arg0;
    arg1[3] = (u32) (arg0 + 1);
    arg1[4] = (u32) (arg0 + 3);
    temp_v0 >>= 2;
    temp_v0 += 2;
    return var_a0 + temp_v0;
}
