typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);

extern FnA enemyAiTable6[];
extern Fn3 enemyMotionTable[];

void updateCommonMotionRoutine(void *arg0, s32 arg1, s32 arg2);

/**
 * Runs one frame of an enemy's behaviour through the seventh AI table copy: dispatches
 * the AI action for the current Routine_1 state, then the shared default motion routine
 * (state 0) or that state's own motion update, passing the Kan/Seq data pointers.
 */
void updateEnemyRoutine6(void *pEm, s32 pKan, s32 pSeq) {
    enemyAiTable6[((u8 *)pEm)[5]](pEm);
    if (((u8 *)pEm)[5] == 0) {
        updateCommonMotionRoutine(pEm, pKan, pSeq);
    } else {
        enemyMotionTable[((u8 *)pEm)[5]](pEm, pKan, pSeq);
    }
}
