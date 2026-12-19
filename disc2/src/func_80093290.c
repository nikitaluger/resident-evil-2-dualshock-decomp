/* identical to func_800932D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80090250(void);
s32 func_8009884C(s32 *arg0, u32 arg1);
extern s32 D_800126C0;
extern s32 D_800126CC;
extern s32 D_800126D8;

s32 func_80093290(u32 *arg0, u32 *arg1) {
    s32 var_a0;
    u32 temp_v0;

    if (*arg0++ != 0x10) {
        return -1;
    }
    arg1[0] = *arg0++;
    if (func_80090250() == 2) {
        func_8009884C(&D_800126C0, 0x10);
    }
    if (func_80090250() == 2) {
        func_8009884C(&D_800126CC, arg1[0]);
    }
    if (func_80090250() == 2) {
        func_8009884C(&D_800126D8, (u32) arg0);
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
