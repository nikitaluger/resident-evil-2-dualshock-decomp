extern s16 gPlayerLife;
extern s16 D_800CFD5A;
extern u16 D_800CFE10;

u32 func_80069538(void) {
    register u32 now_life;
    register u32 max_life;

    now_life = gPlayerLife;
    max_life = D_800CFD5A;
    if (D_800CFE10 == 0) {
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
