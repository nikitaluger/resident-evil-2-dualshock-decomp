typedef struct {
    u8 pad0[8];
    s16 highMax;
    s16 highMin;
    s16 midMax;
    s16 midMin;
    s16 lowMax;
    s16 lowMin;
} AttackWeaponStats;

/** Damage range of one attack power level.  The lowest set bit of modeBits
 *  picks the weapon's power level (low, mid or high); from that level's
 *  upper/lower bounds it derives the maximum and minimum damage and returns
 *  the one-third spread used for damage variation. */
s32 calcAttackDamageRange(AttackWeaponStats *weapon, u8 modeBits, s32 *maxDamage, s32 *minDamage) {
    u32 mode;
    s32 spread;

    mode = 0;
    while (!(modeBits & 1)) {
        modeBits >>= 1;
        mode++;
    }
    switch (mode) {
    case 0:
        spread = (weapon->lowMax - weapon->lowMin) / 3;
        *maxDamage = weapon->lowMax - spread * 2;
        *minDamage = weapon->lowMin - spread * 2;
        break;
    case 1:
        spread = (weapon->lowMax - weapon->lowMin) / 3;
        *maxDamage = weapon->lowMax - spread;
        *minDamage = weapon->lowMin - spread;
        break;
    case 2:
        spread = (weapon->lowMax - weapon->lowMin) / 3;
        *maxDamage = weapon->lowMax;
        *minDamage = weapon->lowMin;
        break;
    case 3:
        spread = (weapon->midMax - weapon->midMin) / 3;
        *maxDamage = weapon->midMax;
        *minDamage = weapon->midMin;
        break;
    case 4:
        spread = (weapon->highMax - weapon->highMin) / 3;
        *maxDamage = weapon->highMax;
        *minDamage = weapon->highMin;
        break;
    case 5:
        spread = (weapon->highMax - weapon->highMin) / 3;
        *maxDamage = weapon->highMax + spread;
        *minDamage = weapon->highMin + spread;
        break;
    case 6:
        spread = (weapon->highMax - weapon->highMin) / 3;
        *maxDamage = weapon->highMax + spread * 2;
        *minDamage = weapon->highMin + spread * 2;
        break;
    }
    return spread;
}
