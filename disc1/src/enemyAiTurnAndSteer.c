void turnTowardPoint(u8 *, s32, s32, s16);
s32 getTurnDirection(u8 *, s32, s32, s16);
void turnAngleToward(u8 *, s16, s16);
s32 Rnd(void);
void playerClimbCheck(u8 *);
extern u8 *gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Enemy AI step: runs the look-around turn, then either switches to routine
 * 0x101 when the target is close, or steers toward the near enemy (when one is
 * close and roughly faced) or toward its own target position, and finally
 * checks for a climbable ledge.
 */
void enemyAiTurnAndSteer(EnemyAiWork *pEm) {
    s32 steerX;
    s32 steerZ;
    s32 steerDir;
    s32 rnd;
    s32 angleOfs;
    u16 timer;
    u16 timer2;
    EnemyAiWork *pNear;
    u16 nearDist;

    pNear = (EnemyAiWork *)gNearEnemies;
    nearDist = gNearEnemyDist;
    if (pEm->flags110 & 1) {
        if (!(pEm->flags21C & 0x1000)) {
            timer = pEm->turnTimer + 1;
            pEm->turnTimer = timer;
            if ((s16)timer >= 0x3D) {
                pEm->flags21C |= 0x1000;
                rnd = Rnd();
                angleOfs = (((rnd >> (Rnd() & 3)) & 1) << 8) - 0x880;
                pEm->turnTimer = 0xF;
                pEm->turnAngle = (s16)(pEm->cdirY - angleOfs);
                return;
            }
        }
        if (!(pEm->flags110 & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(pEm->flags21C & 0x1000)) {
        pEm->turnTimer = 0;
block_7:
        if (pEm->flags21C & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16)pEm->turnTimer != 0) {
        turnAngleToward((u8 *)pEm, pEm->turnAngle, 0x50);
        timer2 = pEm->turnTimer - 1;
        pEm->turnTimer = timer2;
        if ((timer2 << 0x10) == 0) {
            pEm->flags21C &= 0xEFFF;
        }
    } else {
block_11:
        if ((u16)pEm->targetDist < 0xBB8U) {
            pEm->routine = 0x101;
            return;
        }
        if ((nearDist < 0x7D0U) && (getTurnDirection((u8 *)pEm, pNear->posX, pNear->posZ, 0x400) == 0) && (steerDir = -0x38, (pEm->flags110 & 1) == 0)) {
            steerX = pNear->posX;
            steerZ = pNear->posZ;
            turnTowardPoint((u8 *)pEm, steerX, steerZ, steerDir);
        } else {
            steerX = (s32)pEm->targetX;
            steerZ = (s32)pEm->targetZ;
            steerDir = 0x38;
            turnTowardPoint((u8 *)pEm, steerX, steerZ, steerDir);
        }
        playerClimbCheck((u8 *)pEm);
    }
}
