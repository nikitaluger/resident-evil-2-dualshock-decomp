typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);

extern FnA gEnemyThinkRoutines3[];
extern Fn3 gEnemyMoveRoutines[];

void updateCommonMotionRoutine(void *arg0, s32 arg1, s32 arg2);

/**
 * Runs the enemy's per-state AI think handler, then its motion routine. pEm[5]
 * is the AI state: state 0 uses the shared common motion routine, any other
 * state uses the matching entry of gEnemyMoveRoutines. kan and seq are the
 * animation data handed on to the motion routines.
 */
void dispatchEnemyStateHandlers3(void *pEm, s32 kan, s32 seq) {
    gEnemyThinkRoutines3[((u8 *)pEm)[5]](pEm);
    if (((u8 *)pEm)[5] == 0) {
        updateCommonMotionRoutine(pEm, kan, seq);
    } else {
        gEnemyMoveRoutines[((u8 *)pEm)[5]](pEm, kan, seq);
    }
}
