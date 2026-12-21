/* identical to enemyUpdateAiAndMotion (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);
extern FnA enemyAiActionTable11[];
extern Fn3 enemyMotionTable[];

/**
 * Per-frame enemy dispatch (variant 11): byte 5 of the enemy work selects an AI action routine from
 * enemyAiActionTable11 and a motion routine from enemyMotionTable; both are called with the enemy work
 * (the motion routine also gets arg1/arg2).
 */
void enemyUpdateAiAndMotion11(void *pEnemy, s32 arg1, s32 arg2) {
    enemyAiActionTable11[((u8 *)pEnemy)[5]](pEnemy);
    enemyMotionTable[((u8 *)pEnemy)[5]](pEnemy, arg1, arg2);
}
