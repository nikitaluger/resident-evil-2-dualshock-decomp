/* identical to func_800402F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gPlayerStatusFlg;
extern u16 gPlayerLife;
extern s16 gPlayerLifeMax;

/**
 * Adds amount to the player's current life (a herb/medicine effect; a negative amount would hurt),
 * clears bit 0x1000 of the player status flags and clamps the result to gPlayerLifeMax.
 */
void addPlayerLife(s32 amount) {
    u16 newLife;

    newLife = gPlayerLife + amount;
    gPlayerLife = newLife;
    gPlayerStatusFlg &= 0xEFFF;
    if ((s16) newLife > gPlayerLifeMax) {
        gPlayerLife = (u16) gPlayerLifeMax;
    }
}


