/* identical to func_80033370 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800D7636;
void func_800333E0(s32 arg0);

void func_8003338C(void) {
    s32 var_s0;

    var_s0 = D_800D7636;
    if (var_s0 >= 2) {
        do {
            func_800333E0(var_s0);
            var_s0 -= 2;
        } while (var_s0 >= 2);
    }
    func_800333E0(0);
}
