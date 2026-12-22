void turnTowardPoint(u8 *, s32, s32, s16);
s32 getTurnDirection(u8 *, s32, s32, s16);
void turnAngleToward(u8 *, s16, s16);
s32 Rnd(void);
void playerClimbCheck(u8 *);
s32 isTargetInFrontCone(void *, void *);
extern u8 *gNearEnemies;
extern u16 gNearEnemyDist;
extern u8 enemyRoutineIndex[];
extern void (*gEnemyLatchTargetHandlers[])(u8 *, u16);
extern u8 gPlayerWork[];

typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x6E];
    u16 m76;
    char pad78[0x96];
    u16 m10E;
    s32 m110;
    char pad114[0x3D];
    s8 m151;
    char pad152[0x72];
    s16 m1C4;
    s16 m1C6;
    char pad1C8[0x28];
    u32 m1F0;
    char pad1F4[0x28];
    u16 m21C;
    u16 m21E;
    s16 m220;
    char pad222[0x2];
    u16 m224;
} A;

typedef struct {
    char pad0[0x8];
    u8 f8;
    char pad9[0x2F];
    s32 m38;
    char pad3C[0x4];
    s32 m40;
} B;

/**
 * Enemy AI state that tracks the player/nearest enemy and advances toward a target. Handles delayed
 * turn randomization, state transitions by distance, and movement/climb updates while preserving
 * original control flow.
 */
void enemyAiTrackAndApproach(u8 *arg0) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 rndVal;
    s32 turnOffset;
    u16 timer;
    u16 timerAfterDec;
    B *nearEnemy;
    u32 distToPlayer;

    nearEnemy = (B *)gNearEnemies;
    distToPlayer = gNearEnemyDist;
    if (((A *)arg0)->m110 & 1) {
        if (!(((A *)arg0)->m21C & 0x1000)) {
            timer = ((A *)arg0)->m224 + 1;
            ((A *)arg0)->m224 = timer;
            if ((s16)timer >= 0x3D) {
                ((A *)arg0)->m21C |= 0x1000;
                rndVal = Rnd();
                turnOffset = (((rndVal >> (Rnd() & 3)) & 1) << 8) - 0x880;
                ((A *)arg0)->m224 = 0x1E;
                ((A *)arg0)->m220 = (s16)(((A *)arg0)->m76 - turnOffset);
                return;
            }
        }
        if (!(((A *)arg0)->m110 & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(((A *)arg0)->m21C & 0x1000)) {
        ((A *)arg0)->m224 = 0U;
block_7:
        if (((A *)arg0)->m21C & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16)((A *)arg0)->m224 != 0) {
        turnAngleToward(arg0, ((A *)arg0)->m220, 0x28);
        timerAfterDec = ((A *)arg0)->m224 - 1;
        ((A *)arg0)->m224 = timerAfterDec;
        if ((timerAfterDec << 0x10) == 0) {
            ((A *)arg0)->m21C &= 0xEFFF;
        }
    } else {
block_11:
        if (nearEnemy != NULL) {
            if (((A *)arg0)->m151 != 0) {
                gEnemyLatchTargetHandlers[enemyRoutineIndex[nearEnemy->f8]](arg0, ((A *)arg0)->m10E);
            }
            if ((distToPlayer < 0x7D0U) && (distToPlayer < ((A *)arg0)->m1F0)) {
                gEnemyLatchTargetHandlers[enemyRoutineIndex[nearEnemy->f8]](arg0, ((A *)arg0)->m10E);
            }
        }
        if ((u16)((A *)arg0)->m21E < 0x12CU) {
            ((A *)arg0)->m4 = 0xB01;
            return;
        }
        if ((u16)((A *)arg0)->m21E >= 0x1389U) {
            ((A *)arg0)->m4 = 0x201;
            return;
        }
        if ((u16)((A *)arg0)->m21E < 0x7D0U) {
            if (gPlayerWork[5] == 2) {
                if (isTargetInFrontCone(arg0, gPlayerWork) == 0) {
                    ((A *)arg0)->m4 = 0x301;
                    return;
                }
            }
        }
        if ((distToPlayer < 0x5DCU) && (getTurnDirection(arg0, nearEnemy->m38, nearEnemy->m40, 0x4B0) == 0) && (var_a3 = -0x28, (((A *)arg0)->m110 & 1) == 0)) {
            var_a1 = nearEnemy->m38;
            var_a2 = nearEnemy->m40;
        
        turnTowardPoint(arg0, var_a1, var_a2, var_a3);} else {
            var_a1 = (s32)((A *)arg0)->m1C4;
            var_a2 = (s32)((A *)arg0)->m1C6;
            var_a3 = 0x28;
        
        turnTowardPoint(arg0, var_a1, var_a2, var_a3);}
        playerClimbCheck(arg0);
    }
}
