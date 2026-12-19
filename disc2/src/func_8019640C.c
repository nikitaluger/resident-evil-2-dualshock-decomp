/* identical to func_801963F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_80197020[];
extern u8 D_80197021;

void func_8019640C(void) {
    u32 temp_v0_2;
    u8 temp_v0;
    s8 neg;

    temp_v0 = D_80197020[0] + D_80197021;
    D_80197020[0] = temp_v0;
    temp_v0_2 = temp_v0 & 0xFF;
    if ((temp_v0_2 == 0) || (temp_v0_2 >= 0x31U)) {
        s32 v = D_80197021;
        v = (v << 24) >> 24;
        D_80197021 = (u8)-v;
    }
}
