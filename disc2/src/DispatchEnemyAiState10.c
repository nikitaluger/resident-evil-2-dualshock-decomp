typedef void (*EnemyThinkFn)(void *);
typedef void (*EnemyMoveFn)(void *, s32, s32);
extern EnemyThinkFn gEnemyThinkRoutines_A8860[];
extern EnemyMoveFn gEnemyMoveRoutines[];

/**
 * Dispatches an enemy's AI for the current frame by calling the think routine then the move routine
 * selected by the entity's routine_1 state index (byte offset 5).
 */
void DispatchEnemyAiState10(void *enemy, s32 moveArg1, s32 moveArg2) {
    gEnemyThinkRoutines_A8860[((u8 *)enemy)[5]](enemy);
    gEnemyMoveRoutines[((u8 *)enemy)[5]](enemy, moveArg1, moveArg2);
}
