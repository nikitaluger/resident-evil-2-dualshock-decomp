/* identical to func_80060C78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80060750 (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);
extern FnA gEnemyThinkRoutines_A8898[];
extern Fn3 gEnemyMoveRoutines[];

/**
 * Dispatches an enemy's AI for the current frame by calling the think routine then the move routine
 * selected by the entity's routine_1 state index (byte offset 5).
 */
void DispatchEnemyAiState11(void *enemy, s32 moveArg1, s32 moveArg2) {
    gEnemyThinkRoutines_A8898[((u8 *)enemy)[5]](enemy);
    gEnemyMoveRoutines[((u8 *)enemy)[5]](enemy, moveArg1, moveArg2);
}
