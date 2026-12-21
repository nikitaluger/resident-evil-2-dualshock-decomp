/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gPlayerStatus;
extern u16 gPlayerLife;
extern s16 gPlayerLifeMax;

/* Applies healAmount to gPlayerLife (adding through u16 arithmetic), clears the status bit 0x1000 (via & ~0x1000), and clamps gPlayerLife down to gPlayerLifeMax when it exceeds the maximum. Called indirectly through a function-pointer table; used by healing/curative items or commands. */ void applyPlayerHeal(s32 healAmount) {
    u16 temp_v0;

    temp_v0 = gPlayerLife + healAmount;
    gPlayerLife = temp_v0;
    gPlayerStatus &= 0xEFFF;
    if ((s16) temp_v0 > gPlayerLifeMax) {
        gPlayerLife = (u16) gPlayerLifeMax;
    }
}


