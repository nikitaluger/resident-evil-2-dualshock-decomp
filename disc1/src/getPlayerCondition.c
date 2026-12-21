extern s16 gPlayerLife;
extern s16 gPlayerLifeMax;
extern u16 gPlayerPoison;

/* Player condition from current vs max life: returns 0 fine, 1 caution (half or below but above 0x29), 2 caution-low (0x15..0x29), 3 critical (below 0x15), or 4 when poisoned regardless of life. */ u32 getPlayerCondition(void) {
    register u32 life;
    register u32 maxLife;

    life = gPlayerLife;
    maxLife = gPlayerLifeMax;
    if (gPlayerPoison == 0) {
        if (life <= (maxLife >> 1)) {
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
