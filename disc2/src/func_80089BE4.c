/* identical to func_80089C2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_8008A038();
extern u8 D_800C3D70[];
extern char D_800C3D80[];
extern s32 D_800C3E30;
extern s32 D_800C3E34;
extern s32 D_800C3E38;

void func_80089BE4(u8 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s0_b2;
    s32 spbuf[8];
    s32 _pad[2];
    s32 (**var_s4)(s32, s32);
    s32 (*temp_v0_2)(s32, s32);
    s32 (*temp_v0_3)(s32, s32);
    char *var_a0;
    char *var_v0;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a1;
    s32 var_s2;
    s32 var_s3;
    void *var_v0_2;
    char *var_s1;
    s32 (**var_s1_2)(s32, s32);
    s32 temp;

    var_s0 = 7;
    var_v0 = (char *)&spbuf[7];
    do {
        *(s32 *)var_v0 = 0;
        var_s0 -= 1;
        var_v0 -= 4;
    } while (var_s0 >= 0);
    temp = *(s32 *)(D_800C3D70 + 0xC0);
    var_a1 = 0;
    var_s3 = temp;
    var_s0 = 0;
    if (D_800C3E38 > 0) {
        var_s4 = (s32 (**)(s32, s32))&spbuf[0];
        temp_v0 = var_s3 * 0x18;
        var_s1 = (char *)(D_800C3D70 + temp_v0);
        var_s2 = temp_v0;
        do {
            temp_a0 = *(s32 *)var_s1;
            if (temp_a0 != var_a1) {
                func_8008A038(temp_a0, arg0 & 0xFF, arg1);
                temp_v0_2 = (s32 (*)(s32, s32))*(s32 *)(D_800C3D80 + var_s2);
                if (temp_v0_2 != NULL) {
                    *(s32 *)var_s4 = (s32)temp_v0_2;
                }
                var_a1 = *(s32 *)var_s1;
            }
            var_s1 += 0x18;
            var_s3 += 1;
            var_s2 += 0x18;
            if (var_s3 >= 8) {
                var_s1 = (char *)D_800C3D70;
                var_s2 = 0;
                var_s3 = 0;
            }
            var_s4 += 1;
            var_s0 += 1;
        } while (var_s0 < D_800C3E38);
        var_a1 = 0;
    }
    var_a0 = (char *)D_800C3D70;
    D_800C3E38 = 0;
    D_800C3E34 = 0;
    D_800C3E30 = 0;
    loop_2: {
        var_s0_b2 = 3;
        var_v0_2 = var_a0 + 3;
        *(s32 *)var_a0 = 0;
        *(s8 *)(var_a0 + 4) = 0;
        for (; var_s0_b2 >= 0; var_s0_b2 -= 1) {
            *(s8 *)((char *)var_v0_2 + 5) = 0;
            var_v0_2 = (char *)var_v0_2 - 1;
        }
        *(s32 *)(var_a0 + 0xC) = 0;
        *(s32 *)(var_a0 + 0x10) = 0;
        *(s32 *)(var_a0 + 0x14) = 0;
        var_a0 += 0x18;
        var_a1 += 1;
    } if (var_a1 < 8) { goto loop_2; }
    var_s0 = 0;
    var_s1_2 = (s32 (**)(s32, s32))&spbuf[0];
    do {
        temp_v0_3 = *var_s1_2;
        if (temp_v0_3 != NULL) {
            temp_v0_3(arg0 & 0xFF, arg1);
        }
        var_s0 += 1;
        var_s1_2 += 1;
    } while (var_s0 < 8);
}
