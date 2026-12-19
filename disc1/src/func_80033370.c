extern u16 D_800D767E;
void func_800333C4(s32 arg0);

void func_80033370(void) {
    s32 var_s0;

    var_s0 = D_800D767E;
    if (var_s0 >= 2) {
        do {
            func_800333C4(var_s0);
            var_s0 -= 2;
        } while (var_s0 >= 2);
    }
    func_800333C4(0);
}
