/* identical to func_80052D14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CC1A0[];
extern s32 D_800CE500;
extern s32 D_800CE504;
void func_800769F8(s32 arg0);

void func_80052CEC(void) {
    u8 *var_s3;
    u8 *var_s1;
    s32 var_s2;
    u8 *var_s4;
    s32 temp_a0;
    s32 var_s5;
    s32 temp_v1;
    s32 temp_v0;

    var_s3 = D_800CC1A0;
    var_s1 = var_s3 + 0x413C;
    var_s2 = 0x20;
    D_800CE500 = 0;
    D_800CE504 = 0;
    do {
        *(s32 *)var_s1 = 0;
        *(s8 *)(var_s1 + 0x145) = 0;
        var_s1 += 0x1F8;
        var_s2 -= 1;
    } while (var_s2 != 0);
    var_s2 = *(u8 *)(*(u8 **)(var_s3 + 0x213C) + 2);
    var_s4 = *(u8 **)(*(u8 **)(var_s3 + 0x213C) + 0x30);
    var_s1 = var_s3 + 0x413C;
    if (var_s2 != 0) {
        var_s5 = 0x80000000;
        do {
            temp_v1 = *(u8 *)(var_s3 + 0x3A08);
            temp_a0 = *(s32 *)var_s4;
            temp_v0 = *(u8 *)(var_s3 + 0x3A09);
            *(u8 *)(var_s1 + 0x104) = temp_v1;
            *(u8 *)(var_s1 + 0x105) = temp_v0;
            if (*(s32 *)(var_s3 + 0x2360) != temp_a0) {
                *(s32 *)(var_s3 + 0x2360) = temp_a0;
                if (temp_a0 != *(s32 *)(var_s3 + 0x213C)) {
                    func_800769F8(temp_a0);
                } else {
                    *(s32 *)var_s1 = var_s5;
                }
            } else {
                *(u8 *)(var_s1 + 0x104) = *(u8 *)(var_s1 - 0xF4);
                *(u8 *)(var_s1 + 0x105) = *(u8 *)(var_s1 - 0xF3);
            }
            var_s1 += 0x1F8;
            var_s2 -= 1;
            var_s4 += 8;
        } while (var_s2 != 0);
    }
}
