/* identical to func_8007CE70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8007CEBC(s32 *, s32);

void func_8007CE28(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10[10];
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;

    if (!(arg0 & 0xFF)) {
        temp_v1 = arg1 & 0xFF;
        if (temp_v1 == 0) {
            sp10[0] = 0x200;
            sp10[6] = arg2 & 0xFF;
        }
        if (temp_v1 == 1) {
            sp10[0] = 0x100;
            sp10[5] = arg2 & 0xFF;
        }
    }
    temp_a0 = arg0 & 0xFF;
    temp_a1 = arg1 & 0xFF;
    if (temp_a0 == 1) {
        if (temp_a1 == 0) {
            sp10[0] = 0x2000;
            sp10[9] = arg2 & 0xFF;
        }
        if (temp_a1 == temp_a0) {
            sp10[0] = 0x1000;
            sp10[8] = arg2 & 0xFF;
        }
    }
    func_8007CEBC(sp10, temp_a1);
}
