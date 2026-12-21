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
extern void (*gPlayerRoutineInputTbl[])();
extern void (*gPlayerRoutineMotionTbl[])();

/* Runs the player's current routine input handler then its motion handler, each dispatched through its routine-indexed jump table with the enemy work and key state */ void plSetRoutineHandlers(ENEMY_WORK *pWork, unsigned int kan, unsigned int seq) {
    gPlayerRoutineInputTbl[pWork->Routine_1](pWork, gKeyHeld, gKeyTrigger);
    gPlayerRoutineMotionTbl[pWork->Routine_1](pWork, (unsigned int) pWork->pKan_t_ptr, (unsigned int) pWork->pSeq_t_ptr);
}
