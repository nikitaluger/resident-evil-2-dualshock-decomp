/* identical to func_8003C57C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[5];
    unsigned char Routine_1;
    unsigned char pad6[0x108 - 6];
    void *pKan_t_ptr;
    unsigned char pad10C[0x17C - 0x10C];
    void *pSeq_t_ptr;
} ENEMY_WORK;

extern int gKeyHeld;
extern int gKeyTrigger;
extern void (*gPlayerStateRoutines[])();
extern void (*gPlayerMotionRoutines[])();

/**
 * Dispatches by enemy Routine_1: first the state routine (work, gKeyHeld, gKeyTrigger),
 * then the motion/seq routine (work, pKan_t_ptr, pSeq_t_ptr).
 */
void runEnemyStateAndMotion(ENEMY_WORK *enemy, unsigned int kan, unsigned int seq) {
    gPlayerStateRoutines[enemy->Routine_1](enemy, gKeyHeld, gKeyTrigger);
    gPlayerMotionRoutines[enemy->Routine_1](enemy, (unsigned int) enemy->pKan_t_ptr, (unsigned int) enemy->pSeq_t_ptr);
}
