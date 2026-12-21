typedef void (*EnemyThinkFn)(void *);
typedef void (*EnemyMoveFn)(void *, s32, s32);

extern EnemyThinkFn gEnemyThinkRoutines_A8994[];
extern EnemyMoveFn gEnemyMoveRoutines[];

void updateCommonMotionRoutine(void *pEm, s32 Kan, s32 Seq);

/**
 * Runs one AI tick for a type-0 enemy: calls its per-state think routine from
 * gEnemyThinkRoutines_A8994, then runs either the shared state-0 move handler or the
 * shared per-state move routine from gEnemyMoveRoutines, forwarding Kan/Seq.
 */
void DispatchEnemyType0AiState(void *pEm, s32 Kan, s32 Seq) {
    gEnemyThinkRoutines_A8994[((u8 *)pEm)[5]](pEm);
    if (((u8 *)pEm)[5] == 0) {
        updateCommonMotionRoutine(pEm, Kan, Seq);
    } else {
        gEnemyMoveRoutines[((u8 *)pEm)[5]](pEm, Kan, Seq);
    }
}
