s32 isTargetInFrontCone(void *arg0, void *arg1);
s32 turnTowardPoint(void *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 turnAngleToward(void *arg0, s16 arg1, s32 arg2);
s32 Rnd();
s32 playerClimbCheck(void *arg0);
extern u8 D_800CFBFD[];

/**
 * Enemy AI step: while its look-around flag is set, counts up and then turns
 * toward a randomly offset angle; when the turn finishes it picks the next AI
 * routine from the target distance (close, far or a mid-range attack when the
 * global mode byte is 2 and the enemy already faces that target), falling back
 * to steering toward the target position and a climb check.
 */
void enemyAiTurnAndDecide(EnemyAiWork *pEm) {
    s32 rnd;
    s32 angleOfs;
    u16 timer;
    u16 timer2;
    u16 dist;
    u8 *flagP;

    if (pEm->flags110 & 1) {
        if (!(pEm->flags21C & 0x1000)) {
            timer = pEm->turnTimer + 1;
            pEm->turnTimer = timer;
            if ((s16)timer >= 0x3D) {
                pEm->flags21C = pEm->flags21C | 0x1000;
                rnd = Rnd();
                angleOfs = (((rnd >> (Rnd() & 3)) & 1) << 8) - 0x880;
                pEm->turnTimer = 0x1E;
                pEm->turnAngle = (s16)(pEm->cdirY - angleOfs);
                return;
            }
        }
    }
    if (!(pEm->flags110 & 1)) {
        if (!(pEm->flags21C & 0x1000)) {
            pEm->turnTimer = 0;
        }
    }
    if (pEm->flags21C & 0x1000) {
        if ((s16)pEm->turnTimer != 0) {
            turnAngleToward(pEm, pEm->turnAngle, 0x28);
            timer2 = pEm->turnTimer - 1;
            pEm->turnTimer = timer2;
            if ((timer2 << 0x10) == 0) {
                pEm->flags21C = pEm->flags21C & 0xEFFF;
            }
            return;
        }
    }
    dist = pEm->targetDist;
    if (dist < 0x12C) {
        pEm->routine = 0xB01;
        return;
    }
    if (dist >= 0x1389) {
        pEm->routine = 0x201;
        return;
    }
    if (dist < 0x7D0) {
        u8 *flagP;
        flagP = &D_800CFBFD;
        if ((*flagP == 2) && (isTargetInFrontCone(pEm, flagP - 5) == 0)) {
            pEm->routine = 0x301;
            return;
        }
    }
    turnTowardPoint(pEm, pEm->targetX, pEm->targetZ, 0x28);
    playerClimbCheck(pEm);
}
