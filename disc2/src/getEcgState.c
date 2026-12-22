/* identical to getEcgState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gPlayerLife;
extern s16 gPlayerLifeMax;
extern u16 gPlayerDamageFlag;

/* Classifies the player's health into the ECG (heart-rate monitor) state used by the status screen and item-get sequence: 0 fine, 1 caution, 2 caution with low life, 3 danger, 4 when the damage/poison flag is set. */ u32 getEcgState(void) {
    register u32 life;
    register u32 lifeMax;

    life = gPlayerLife;
    lifeMax = gPlayerLifeMax;
    if (gPlayerDamageFlag == 0) {
        if (life <= (lifeMax >> 1)) {
            if (life >= 0x29) {
                return 1;
            }
            if (life < 0x15) {
                return 3;
            }
            return 2;
        }
        return 0;
    }
    return 4;
}
