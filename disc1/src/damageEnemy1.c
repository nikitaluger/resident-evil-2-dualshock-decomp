extern u8 *gEnemy1Ptr;
extern u16 gEnemy1Life;
s32 isEnemyInFrontSector(u8 *arg0, u8 *arg1);

/**
 * Applies damage to the global gEnemy1Ptr target: decrements its life and mirrored life counter, enters
 * damage routine/state, and returns hit/death status based on the requested damage mode.
 */
u32 damageEnemy1(register u8 *pEm, register s32 damage, register u32 mode) {
    u8 *pTarget;

    pTarget = gEnemy1Ptr;
    if (pTarget[0x1D3] != 0) {
        return pTarget[0x1D3];
    }
    *(s16 *)(pTarget + 0x156) -= damage;
    gEnemy1Life -= damage;
    *(s32 *)(pTarget + 4) = 2;
    if (mode & 2) {
        *(s8 *)(pTarget + 5) = 2;
    }
    *(u8 *)(pTarget + 5) += isEnemyInFrontSector(pEm, pTarget);
    if (mode & 1) {
        if (*(s16 *)(pTarget + 0x156) < 0) {
            *(s16 *)(pTarget + 0x156) = 0;
            gEnemy1Life = 0;
        }
        return 0;
    }
    if (mode == 0) {
        if (*(s16 *)(pTarget + 0x156) < 0) {
            *(s32 *)(pTarget + 4) = 3;
            return 2;
        }
        return 0;
    }
}
