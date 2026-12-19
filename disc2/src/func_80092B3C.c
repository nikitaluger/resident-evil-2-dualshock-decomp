/* identical to func_80092B84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B279C;
extern s32 D_800B27C0;
extern s32 D_800B27C4;
void func_80092C84(void);
s32 func_800926F4(void);
s32 func_80092CB8(void);

s32 func_80092B3C(s32 arg0) {
    s32 temp_s0;
    s32 var_v0;

    if (arg0 == 0) {
        func_80092C84();
        goto loop_3_test;
loop_3:
        func_800926F4();
        var_v0 = -1;
        if (func_80092CB8() != 0) {
            return var_v0;
        }
loop_3_test:
        if (D_800B27C0 != D_800B27C4) {
            goto loop_3;
        }
        goto loop_6_test;
loop_6:
        var_v0 = -1;
        if (func_80092CB8() != 0) {
            return var_v0;
        }
loop_6_test:
        if (!(*D_800B279C & 0x01000000) && (*D_800B2790 & 0x04000000)) {
            return 0;
        }
        goto loop_6;
    }
    temp_s0 = (D_800B27C0 - D_800B27C4) & 0x3F;
    if (temp_s0 != 0) {
        func_800926F4();
    }
    if ((*D_800B279C & 0x01000000) || !(*D_800B2790 & 0x04000000)) {
        if (temp_s0 == 0) {
            return 1;
        }
        return temp_s0;
    }
    return temp_s0;
}
