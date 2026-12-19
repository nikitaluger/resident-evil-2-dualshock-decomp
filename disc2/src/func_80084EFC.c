/* identical to func_80084F44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80084F78();
extern s32 D_800AB6A8;
extern s32 *D_800AB6B0;

void func_80084EFC(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
char __repair_stack_padding[8];
    char *var_a1;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 n;
    s32 mask;
    s32 key;

    n = D_800AB6A8;
    var_a1 = arg1;
    var_a3 = arg3;
    var_a2 = 0;
    if (n > 0) {
        mask = 0x40000000;
        key = arg0 | 0x80000000;
        var_a3 = n;
        var_a1 = D_800AB6B0;
loop_2:
        temp_v1 = *(s32 *)var_a1;
        if (!(temp_v1 & mask)) {
            var_a2 += 1;
            if (temp_v1 == arg0) {
                *(s32 *)var_a1 = key;
            } else {
                var_a1 += 8;
                if (var_a2 < var_a3) {
                    goto loop_2;
                }
            }
        }
    }
    func_80084F78(arg0, var_a1, var_a2, var_a3);
}
