typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[4];
    unsigned int Routine_word;
    unsigned char pad8[0x14C - 8];
    unsigned char Move_no;
    unsigned char Move_cnt;
    unsigned char pad14E[0x1CC - 0x14E];
    unsigned short Sce_flg;
    unsigned char pad1CE[6];
    unsigned short Sce_free0;
    unsigned short Sce_free1;
} WORK;

/**
 * Executes the SCE move command: reads the mode, move number and flag from the four-byte command
 * stream, resets the enemy's move counter and SCE free fields, programs its routine word, move number
 * and flag, advances the stream by 4 and returns 1.
 */
int sceExecMoveCommand(SCE_TASK *pSce) {
    unsigned char *pCmd;
    WORK *pEnemy;
    unsigned int Move_no;
    unsigned short flag;
    unsigned int mode;

    pCmd = pSce->Data;
    pEnemy = (WORK *) pSce->pWork;
    Move_no = pCmd[2];
    flag = pCmd[3];
    mode = pCmd[1];
    pEnemy->Move_cnt = 0;
    pEnemy->Sce_free0 = 0;
    pEnemy->Sce_free1 = 0;
    *(unsigned int *) &pEnemy->Routine_word = (mode << 8) | 4;
    pEnemy->Move_no = Move_no;
    pEnemy->Sce_flg = flag;
    pSce->Data += 4;
    return 1;
}
