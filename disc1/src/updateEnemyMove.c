struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *gEnemy1Ptr;
extern s32 gStopFlags;
extern void *gEnemyMoveRoutines[];
extern void *gEnemyIdMoveHandlers[];
void updateEnemyAimPos(u8 *arg0);
void updateEnemyNeckAim(u8 *arg0, s16 arg1);
void checkActorBoxCollision(u8 *arg0);
void Sca_ck_em(u8 *arg0, s32 arg1);

/**
 * Updates one enemy's movement/AI for the frame: refreshes aim, dispatches the routine and
 * per-id handlers when not stopped, updates neck aim, then applies post-move steps.
 */
void updateEnemyMove(register u8 *pEm) {
    u32 stopMask;
    u32 stopFlags;
    u32 tv0[4];
    struct SVECTOR sv0;

    (void)tv0;
    (void)sv0;
    updateEnemyAimPos(pEm);
    if (pEm == gEnemy1Ptr) {
        stopFlags = gStopFlags;
        stopMask = 0x40000000;
    } else {
        stopFlags = gStopFlags;
        stopMask = 0x20000000;
    }
    if ((stopFlags & stopMask) == 0) {
        ((void (*)(u8 *, s32, s32))gEnemyMoveRoutines[pEm[4]])(pEm, *(s32 *)(pEm + 0x108), *(s32 *)(pEm + 0x17C));
        updateEnemyNeckAim(pEm, *(s16 *)(pEm + 0x76));
        ((void (*)(u8 *))gEnemyIdMoveHandlers[pEm[8]])(pEm);
        checkActorBoxCollision(pEm);
        if ((pEm[8] == 0x45) || (pEm[8] == 0x4F)) {
            Sca_ck_em(pEm, 0x800);
        } else {
            Sca_ck_em(pEm, 0x1000);
        }
    }
}
