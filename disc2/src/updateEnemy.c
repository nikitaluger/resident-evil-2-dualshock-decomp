/* identical to func_8005CFC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *g_pEnemy;
extern s32 gSystemFlags;
extern void *gActorRoutineTable[];
extern void *gActorModelTable[];
void updateEnemyAimPos(u8 *arg0);
void UpdatePartsNeckAim(u8 *arg0, s16 arg1);
void resolveActorCollisions(u8 *arg0);
void checkActorFloorCollision(u8 *arg0, s32 arg1);

/**
 * Per-frame update for one enemy actor: refreshes its aim point, runs the routine handler and the neck
 * aim, dispatches the model-specific update, resolves box collisions with the other actors and
 * performs the floor collision check. Everything after the aim update is skipped while the global
 * pause flag that applies to this actor is set.
 */
void updateEnemy(register u8 *pEm) {
    u32 pauseMask;
    u32 sysFlags;
    u32 spareWords[4];
    struct SVECTOR spareVec;

    (void)spareWords;
    (void)spareVec;
    updateEnemyAimPos(pEm);
    if (pEm == g_pEnemy) {
        sysFlags = gSystemFlags;
        pauseMask = 0x40000000;
    } else {
        sysFlags = gSystemFlags;
        pauseMask = 0x20000000;
    }
    if ((sysFlags & pauseMask) == 0) {
        ((void (*)(u8 *, s32, s32))gActorRoutineTable[pEm[4]])(pEm, *(s32 *)(pEm + 0x108), *(s32 *)(pEm + 0x17C));
        UpdatePartsNeckAim(pEm, *(s16 *)(pEm + 0x76));
        ((void (*)(u8 *))gActorModelTable[pEm[8]])(pEm);
        resolveActorCollisions(pEm);
        if ((pEm[8] == 0x45) || (pEm[8] == 0x4F)) {
            checkActorFloorCollision(pEm, 0x800);
        } else {
            checkActorFloorCollision(pEm, 0x1000);
        }
    }
}
