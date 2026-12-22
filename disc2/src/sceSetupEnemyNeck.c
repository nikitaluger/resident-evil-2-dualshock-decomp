/* identical to func_80058DAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned int Be_flg;
    unsigned int Routine_word;
    unsigned char Id;
    unsigned char pad9[0x10E - 9];
    unsigned short Type;
    unsigned char pad110[0x156 - 0x110];
    short Life;
    unsigned char pad158[0x162 - 0x158];
    short Max_life;
    unsigned char pad164[0x1B8 - 0x164];
    void *pEnemy_neck;
    unsigned char pad1BC[4];
    unsigned char Neck_flg;
    unsigned char pad1C1[0x21C - 0x1C1];
    unsigned short Free2_word;
} ENEMY_WORK;

extern unsigned short gEnemyNeckLife;
extern struct { int value; } gGameStatusFlag;
extern unsigned char gPlayerWork;

/**
 * SCE task command: sets up an enemy neck targeting the player. Clears the neck
 * flag, sets the routine word, marks the type bit, stores the enemy life and max
 * life, clears a Free2 flag for special enemy ids, advances the task data
 * pointer, and returns 1.
 */
int sceSetupEnemyNeck(SCE_TASK *sceTask) {
    ENEMY_WORK *enemyWork;

    enemyWork = (ENEMY_WORK *) sceTask->pWork;
    *(unsigned int *) &enemyWork->Routine_word = 0x1;
    enemyWork->pEnemy_neck = (void *) &gPlayerWork;
    enemyWork->Neck_flg = 0;
    enemyWork->Type = (enemyWork->Type & 0xAFFF) | 0x400;
    gGameStatusFlag.value |= 0x10000000;
    enemyWork->Life = (short) gEnemyNeckLife;
    enemyWork->Max_life = 200;
    if ((enemyWork->Id == 0x45) || (enemyWork->Id == 0x4F)) {
        *(unsigned short *) &enemyWork->Free2_word &= 0xDFFF;
    }
    sceTask->Data++;
    return 1;
}
