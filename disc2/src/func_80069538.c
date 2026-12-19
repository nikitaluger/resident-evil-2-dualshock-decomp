/* identical to func_80069538 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800CFD06;
extern s16 D_800CFD12;
extern u16 D_800CFDC8;

u32 func_80069538(void) {
    register u32 now_life;
    register u32 max_life;

    now_life = D_800CFD06;
    max_life = D_800CFD12;
    if (D_800CFDC8 == 0) {
        if (now_life <= (max_life >> 1)) {
            if (now_life >= 0x29) {
                return 1;
            }
            if (now_life < 0x15) {
                return 3;
            }
            return 2;
        }
        return 0;
    }
    return 4;
}
