/* identical to func_800920AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80092C84(void);
s32 func_80092CB8(void);
extern s16 D_800B26C0;
extern s16 D_800B26C2;
extern volatile s32 *D_800B278C;
extern volatile s32 *D_800B2790;
extern volatile s32 **D_800B2794;
extern volatile s32 *D_800B2798;
extern volatile s32 *D_800B279C;

s32 func_80092064(void *arg0, s32 *arg1) {
    s16 temp_a1;
    s16 temp_a1_2;
    s16 var_a0;
    s16 var_v1;
    char *var_s2;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s4;
    s32 var_v0_2;

    var_s2 = (char *)arg1;
    func_80092C84();
    temp_a1 = ((s16 *)arg0)[2];
    if (temp_a1 >= 0) {
        var_v1 = temp_a1;
        if (D_800B26C0 < temp_a1) {
            var_v1 = D_800B26C0;
        }
    } else {
        var_v1 = 0;
    }
    ((s16 *)arg0)[2] = var_v1;
    temp_a1_2 = ((s16 *)arg0)[3];
    if (temp_a1_2 >= 0) {
        var_a0 = temp_a1_2;
        if (D_800B26C2 < temp_a1_2) {
            var_a0 = D_800B26C2;
        }
    } else {
        var_a0 = 0;
    }
    var_v0_2 = var_a0 << 0x10;
    temp_v1 = (((s16 *)arg0)[2] * (var_v0_2 >> 0x10)) + 1;
    ((s16 *)arg0)[3] = var_a0;
    temp_a0 = temp_v1 / 2;

    if (temp_a0 <= 0) {
        return -1;
    }
    var_s0 = temp_a0 % 16;
    var_s4 = temp_a0 / 16;
    {
        if (!(*D_800B2790 & 0x04000000)) {
            do {
                if (func_80092CB8() != 0) {
                    return -1;
                }
            } while (!(*D_800B2790 & 0x04000000));
        }
        *D_800B2790 = 0x04000000;
        *D_800B278C = 0x01000000;
        *D_800B278C = 0xC0000000;
        *D_800B278C = ((s32 *)arg0)[0];
        *D_800B278C = ((s32 *)arg0)[1];
        if (!(*D_800B2790 & 0x08000000)) {
            do {
                if (func_80092CB8() != 0) {
                    return -1;
                }
            } while (!(*D_800B2790 & 0x08000000));
        }
        var_s0--;
        if (var_s0 != -1) {
            do {
                *(s32 *)var_s2 = *D_800B278C;
                var_s2 += 4;
                var_s0 -= 1;
            } while (var_s0 != -1);
        }
        if (var_s4 != 0) {
            *D_800B2790 = 0x04000003;
            *D_800B2794 = (s32 *)var_s2;
            temp_v0 = (var_s4 << 0x10) | 0x10;
            *D_800B2798 = temp_v0;
            *D_800B279C = 0x01000200;
        }
        return 0;
}
}
