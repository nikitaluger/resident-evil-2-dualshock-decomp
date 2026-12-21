/* Partial view of an actor work header (the 0x1F8-byte entries of the room actor array). */
typedef struct {
    s32 flags;      /* 0x00: bit 0 = actor is active */
    u8 pad4[4];
    u8 kind;        /* 0x08: only kind 2 gets its mizu cell subdivided */
} ActorWork;

extern void SubdivideMizuCellForTarget(s32 pOwork, s32 sizeX, s32 sizeZ, ActorWork *pTarget);
extern u8 *gRoomWork;
extern ActorWork **gEnemyPtrRange;
extern ActorWork gMotionWork[];
extern ActorWork *g_pEnemy;
extern ActorWork *gDefaultTimer[];

/**
 * Subdivides the water-surface cells under every active actor so their water
 * polygons are re-projected into this frame's ordering table.  It runs the
 * subdivision for the first motion-work entry, the current enemy, the kind-2
 * entries of the room actor array and the actor pointers from gDefaultTimer up
 * to gEnemyPtrRange, skipping entries whose active bit is clear.
 */
void subdivideMizuForAllActors(s32 pOwork, s32 sizeX, s32 sizeZ) {
    ActorWork *pMotionWork = gMotionWork;
    ActorWork **ppActor;
    ActorWork *pActor;
    ActorWork *pActorEnd;

    SubdivideMizuCellForTarget(pOwork, sizeX, sizeZ, *(ActorWork **)pMotionWork);
    if (g_pEnemy->flags & 1) {
        SubdivideMizuCellForTarget(pOwork, sizeX, sizeZ, g_pEnemy);
    }
    pActor = (ActorWork *)((u8 *)pMotionWork + 0x510);
    pActorEnd = (ActorWork *)((u8 *)pActor + ((u32)gRoomWork[2] * 0x1F8));
    if (pActor < pActorEnd) {
        do {
            if ((pActor->flags & 1) && (pActor->kind == 2)) {
                SubdivideMizuCellForTarget(pOwork, sizeX, sizeZ, pActor);
            }
            pActor = (ActorWork *)((u8 *)pActor + 0x1F8);
        } while (pActor < pActorEnd);
    }
    ppActor = gDefaultTimer;
    if (gEnemyPtrRange != gDefaultTimer) {
        do {
            pActor = *ppActor;
            if (pActor->flags & 1) {
                SubdivideMizuCellForTarget(pOwork, sizeX, sizeZ, pActor);
            }
            ppActor++;
        } while (ppActor != gEnemyPtrRange);
    }
}
