/* identical to func_801BFE5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_8009DDF1[];
extern char D_801C3E20[];
extern char D_801C4264[];
extern char D_801C4588[];

s16 func_801BFE5C(s32 arg0) {
    s32 var_a2;
    u32 var_a0;
    char *var_a1;
    u8 temp_v1;

    var_a2 = 0;
    var_a1 = *(u16 *)(D_801C4264 + (arg0 * 2)) + D_801C3E20;
    for (;;) {
        temp_v1 = *(u8 *)var_a1;
        if (temp_v1 >= 0xEEU) {
            var_a0 = 0;
loop_3:
            if (*(u8 *)var_a1 == *(D_801C4588 + var_a0)) {
                if (var_a0 == 0) {
                    break;
                }
                var_a1 += 1;
                goto inc_p;
            }
            var_a0 += 1;
            if (var_a0 < 6U) {
                goto loop_3;
            }
inc_p:
            var_a1 += 1;
        } else {
            if (temp_v1 < 0x57U) {
                var_a2 += *(s8 *)((temp_v1 * 2) + D_8009DDF1);
            } else {
                var_a2 += 0xE;
            }
            var_a1 += 1;
            continue;
        }
    }
    return var_a2;
}
