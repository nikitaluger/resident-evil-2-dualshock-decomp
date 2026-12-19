/* identical to func_80098774 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u32 D_800CBBE4;
extern u32 D_800E8948;

s32 func_8009872C(void) {
    u32 var_a0;

    var_a0 = *(volatile u16 *)0x1F801120 & 0xFFFF;
    if (var_a0 < D_800CBBE4) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            var_a0 += *(volatile u16 *)0x1F801128;
        } else {
            var_a0 += 0x10000;
        }
    }
    if ((*(volatile u16 *)0x1F801124 & 0x200) != 0) {
        return (var_a0 - D_800CBBE4) >= D_800E8948;
    } else {
        return ((var_a0 - D_800CBBE4) >> 3) >= D_800E8948;
    }
}
