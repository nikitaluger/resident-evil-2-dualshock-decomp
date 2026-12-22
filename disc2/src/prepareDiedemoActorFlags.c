#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 isqrt();
extern s32 gEnemyPtrRange;
extern s32 gSysFlag[];
extern s32 gPlayerWork;
extern s8 gActorClimbFlag[];
extern s32 doorSoundPos;
extern s32 gPlayerPosZ;
extern void *gPlayerPtr;
extern void *g_pEnemy;
extern u8 func_801938A4;

/**
 * Prepares actor flags for a diedemo camera sequence: marks enemies/player-side
 * actors as hidden or active based on system state and distance to the camera target.
 */
void prepareDiedemoActorFlags(void) {
    register s8 *enemy;
    register s8 **enemyPtr;
    s32 *endPtr;
    s32 flagMask;

    if ((gSysFlag[0] & 4) != 0) {
        enemyPtr = (s8 **)((s8 *)&gSysFlag[0] + 0x2A4);
        if ((s8 *)gEnemyPtrRange != (s8 *)enemyPtr) {
            flagMask = 0x80000;
            endPtr = (s32 *)((s8 *)gSysFlag - 0x1840);
            do {
                enemy = *enemyPtr;
                if ((M2C_FIELD(enemy, s32 *, 0) & 1) != 0) {
                    M2C_FIELD(enemy, s32 *, 0) |= flagMask;
                }
                enemyPtr++;
            } while (enemyPtr != (s8 **)*endPtr);
        }
        (*(s32 *)((s8 *)gActorClimbFlag + 0x2)) |= 0x80000;
        return;
    }
    enemyPtr = (s8 **)((s8 *)&gSysFlag[0] + 0x2A4);
    if ((s8 *)gEnemyPtrRange != (s8 *)enemyPtr) {
        do {
            enemy = *enemyPtr;
            if ((M2C_FIELD(enemy, s32 *, 0) & 1) != 0) {
                if ((M2C_FIELD(enemy, u16 *, 0x10E) & 0xC400) != 0) {
                    M2C_FIELD(enemy, s32 *, 0) |= 0x80000;
                } else if ((func_801938A4 & 1) == 0) {
                    if (isqrt((doorSoundPos - M2C_FIELD(enemy, s32 *, 0x38)) * (doorSoundPos - M2C_FIELD(enemy, s32 *, 0x38)) + (gPlayerPosZ - M2C_FIELD(enemy, s32 *, 0x40)) * (gPlayerPosZ - M2C_FIELD(enemy, s32 *, 0x40))) < 0x1C21) {
                        goto near_set;
                    }
                    if (M2C_FIELD(enemy, u8 *, 8) != 41) {
                        M2C_FIELD(enemy, s32 *, 0) |= 0x80000;
                    }
                } else {
                    if (isqrt((M2C_FIELD(g_pEnemy, s32 *, 0x38) - M2C_FIELD(enemy, s32 *, 0x38)) * (M2C_FIELD(g_pEnemy, s32 *, 0x38) - M2C_FIELD(enemy, s32 *, 0x38)) + (M2C_FIELD(g_pEnemy, s32 *, 0x40) - M2C_FIELD(enemy, s32 *, 0x40)) * (M2C_FIELD(g_pEnemy, s32 *, 0x40) - M2C_FIELD(enemy, s32 *, 0x40))) >= 0x1C21) {
                        if (M2C_FIELD(enemy, u8 *, 8) != 41) {
                            M2C_FIELD(enemy, s32 *, 0) |= 0x80000;
                        }
                    } else {
near_set:
                        M2C_FIELD(enemy, s32 *, 0) |= 8;
                    }
                }
            }
            enemyPtr++;
        } while (enemyPtr != (s8 **)gEnemyPtrRange);
    }
    if ((func_801938A4 & 1) == 0) {
        *(s32 *)gPlayerPtr &= 0xFFF7FFFF;
        *(s32 *)gPlayerPtr |= 8;
        return;
    }
    *M2C_FIELD(g_pEnemy, s32 **, 0x1B4) &= 0xFFF7FFFF;
    *M2C_FIELD(g_pEnemy, s32 **, 0x1B4) |= 8;
    (*(s32 *)((s8 *)gActorClimbFlag + 0x2)) |= 0x80000;
    M2C_FIELD(g_pEnemy, s32 *, 0) &= 0xFFF7FFFF;
}
