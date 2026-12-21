typedef struct {
    unsigned char pad[0x1C];
    unsigned char *scriptData; /* scenario script cursor, advanced after the command */
    unsigned char pad2[0x134];
    void *pEnemyWork;          /* the enemy work this task drives */
} SceTask;

/* Partial ENEMY_WORK view touched by the scenario enemy init command. */
typedef struct {
    unsigned int flags;
    unsigned int routineWord; /* Routine_0..Routine_3 as one word */
    unsigned char id;
    unsigned char pad9[0x10E - 9];
    unsigned short type;
    unsigned char pad110[0x156 - 0x110];
    short life;
    unsigned char pad158[0x162 - 0x158];
    short maxLife;
    unsigned char pad164[0x1B8 - 0x164];
    void *pNeckTarget;
    unsigned char pad1BC[4];
    unsigned char neckFlag;
    unsigned char pad1C1[0x21C - 0x1C1];
    unsigned short free2Word;
} EnemyInitView;

extern unsigned short gEnemy1Life;
extern struct { int value; } gGameStatusFlags;
extern unsigned char gPlayerWork;

/**
 * Scenario-enemy task command that initializes the enemy work it drives: sets AI routine 1,
 * aims the neck at the player, sets the type bit 0x400 and a global status bit, copies the
 * cached enemy life into Life with max life 200, and clears a Free2 bit for enemy ids 0x45/0x4F.
 * Advances the task's script cursor and returns 1.
 */
int sceInitEnemy(SceTask *pTask) {
    EnemyInitView *pEnemy;

    pEnemy = (EnemyInitView *) pTask->pEnemyWork;
    *(unsigned int *) &pEnemy->routineWord = 0x1;
    pEnemy->pNeckTarget = (void *) &gPlayerWork;
    pEnemy->neckFlag = 0;
    pEnemy->type = (pEnemy->type & 0xAFFF) | 0x400;
    gGameStatusFlags.value |= 0x10000000;
    pEnemy->life = (short) gEnemy1Life;
    pEnemy->maxLife = 200;
    if ((pEnemy->id == 0x45) || (pEnemy->id == 0x4F)) {
        *(unsigned short *) &pEnemy->free2Word &= 0xDFFF;
    }
    pTask->scriptData++;
    return 1;
}
