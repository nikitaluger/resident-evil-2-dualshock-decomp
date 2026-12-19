/* identical to func_8008BA60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD1F4;
extern u8 D_800AD1F8;
extern u8 D_800AD1F9;
extern s32 D_800AD210;
extern s32 D_800AD214;
extern u8 D_800AD221;
extern s32 D_800AD234;
extern s32 (*volatile D_800C3EC4)(s32 arg0, u8 *arg1);

void func_8008BA18(s32 arg0, u8 *arg1) {
    s32 temp_a2;

    temp_a2 = arg0 & 0xFF;
    if (temp_a2 == 2) {
        if (D_800AD1F8 == 0xE) {
            if ((D_800AD221 ^ D_800AD1F9) & 0x80) {
                D_800AD214 = 0xF;
                D_800AD210 = temp_a2;
                D_800AD234 = 3;
            }
            D_800AD221 = D_800AD1F9;
        }
    }
    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            D_800AD210 = 2;
            D_800AD214 = 0xC;
            if ((D_800C3EC4 != NULL) && (D_800AD1F4 != 0)) {
                D_800C3EC4(5, arg1);
            }
        } else {
            D_800AD210 = 1;
            D_800AD214 = 0xB;
        }
    }
}
