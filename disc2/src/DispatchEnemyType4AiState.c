/* identical to func_8006432C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80063CEC (matched), with its names changed by decompdecomp */
typedef void (*EnemyThinkFn)(void *);
typedef void (*EnemyMoveFn)(void *, s32, s32);

extern EnemyThinkFn gEnemyThinkRoutines_A8A74[];
extern EnemyMoveFn gEnemyMoveRoutines[];

void updateCommonMotionRoutine(void *pEm, s32 Kan, s32 Seq);

/**
 * Runs one AI tick for a type-4 enemy: calls its per-state think routine from
 * gEnemyThinkRoutines_A8A74, then runs either the shared state-0 move handler or the
 * shared per-state move routine from gEnemyMoveRoutines, forwarding Kan/Seq.
 */
void DispatchEnemyType4AiState(void *pEm, s32 Kan, s32 Seq) {
    gEnemyThinkRoutines_A8A74[((u8 *)pEm)[5]](pEm);
    if (((u8 *)pEm)[5] == 0) {
        updateCommonMotionRoutine(pEm, Kan, Seq);
    } else {
        gEnemyMoveRoutines[((u8 *)pEm)[5]](pEm, Kan, Seq);
    }
}
