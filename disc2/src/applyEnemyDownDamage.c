extern u8 *g_pEnemy;
extern u16 gEnemyNeckLife;
s32 isFacingDirection(u8 *arg0, u8 *arg1);

/**
 * Applies knockdown ("down") damage to the current enemy: subtracts the damage
 * from its down-life counter and from the global down-life total, puts it in
 * action state 2 and bumps its reaction sub-state when it faces the attacker.
 * Mode bit 1 resets the sub-state; mode bit 0 clamps the counter at zero, and
 * mode 0 switches the enemy to action 3 (getting up) once the counter runs out.
 */
u32 applyEnemyDownDamage(register u8 *attacker, register s32 damage, register u32 mode) {
    u8 *victim;

    victim = g_pEnemy;
    if (victim[0x1D3] != 0) {
        return victim[0x1D3];
    }
    *(s16 *)(victim + 0x156) -= damage;
    gEnemyNeckLife -= damage;
    *(s32 *)(victim + 4) = 2;
    if (mode & 2) {
        *(s8 *)(victim + 5) = 2;
    }
    *(u8 *)(victim + 5) += isFacingDirection(attacker, victim);
    if (mode & 1) {
        if (*(s16 *)(victim + 0x156) < 0) {
            *(s16 *)(victim + 0x156) = 0;
            gEnemyNeckLife = 0;
        }
        return 0;
    }
    if (mode == 0) {
        if (*(s16 *)(victim + 0x156) < 0) {
            *(s32 *)(victim + 4) = 3;
            return 2;
        }
        return 0;
    }
}
