typedef void (*EnemyThinkFn)(void *);
typedef void (*EnemyMoveFn)(void *, s32, s32);

extern EnemyThinkFn gEnemyThinkRoutines_A8BC4[];
extern EnemyMoveFn gEnemyMoveRoutines[];

void updateCommonMotionRoutine(void *pEm, s32 kan, s32 seq);

/**
 * Runs one AI tick for a type-10 enemy: calls its per-state think handler from
 * gEnemyThinkRoutines_A8BC4, then runs either the shared state-0 motion routine
 * or the matching per-state routine from gEnemyMoveRoutines, forwarding the
 * animation data (kan, seq).
 */
void DispatchEnemyType10AiState(void *pEm, s32 kan, s32 seq) {
    gEnemyThinkRoutines_A8BC4[((u8 *)pEm)[5]](pEm);
    if (((u8 *)pEm)[5] == 0) {
        updateCommonMotionRoutine(pEm, kan, seq);
    } else {
        gEnemyMoveRoutines[((u8 *)pEm)[5]](pEm, kan, seq);
    }
}
