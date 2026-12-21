/* identical to getEcgState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gPlayerLife;
extern s16 D_800CFD12;
extern u16 gPlayerDamageFlag;

u32 getEcgState(void) {
    register u32 now_life;
    register u32 max_life;

    now_life = gPlayerLife;
    max_life = D_800CFD12;
    if (gPlayerDamageFlag == 0) {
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
