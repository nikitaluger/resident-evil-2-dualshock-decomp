/* identical to func_801BFD9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 D_8009DDF1[];
extern char D_801C3E20[];
extern u16 D_801C4264[];
extern u8 D_801C4588[];

s32 func_801BFD9C(s32 arg0, s32 arg1) {
    s32 var_a3;
    u32 var_a0;
    u8 *var_a2;
    u8 temp_v1;

    var_a3 = 0;
    var_a2 = (u8 *)(D_801C3E20 + D_801C4264[arg0]);
    for (;;) {
        temp_v1 = *var_a2;
        if (temp_v1 >= 0xEE) {
            for (var_a0 = 0; var_a0 < 6; var_a0++) {
                if (*var_a2 == D_801C4588[var_a0]) {
                    if (var_a0 == 0) {
                        goto end;
                    }
                    var_a2++;
                    break;
                }
            }
            var_a2++;
        } else {
            if ((arg1 != 0) && (temp_v1 < 0x57)) {
                var_a3 += D_8009DDF1[temp_v1 * 2];
            } else {
                var_a3 += 0xE;
            }
            var_a2++;
        }
    }
end:
    return ((0x140 - var_a3) << 15) >> 16;
}
