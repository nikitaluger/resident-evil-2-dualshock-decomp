typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;       /* 0x1C current position in the opcode stream */
} SCE_TASK;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

void *sceGetWorkMatrix(signed char, signed char);
void espSpawnEffect(unsigned int, int, void *, SVECTOR *, SVECTOR *);

/**
 * Scene opcode handler that spawns an ESP effect. The 22-byte opcode holds a
 * packed effect id/type, a work-matrix selector, the effect bits and two
 * vectors (position and direction); it advances the task's data pointer past
 * the opcode and returns 1.
 */
int sceSpawnEffect(SCE_TASK *pSce) {
    unsigned char *pCmd;
    unsigned int idType;
    int matSel;
    unsigned int effectBit;
    void *pMat;
    SVECTOR pos;
    SVECTOR dir;

    pCmd = pSce->Data;
    idType = *(unsigned short *) (pCmd + 2);
    matSel = (short) ((unsigned short *) pCmd)[2];
    pMat = sceGetWorkMatrix((signed char) matSel, matSel >> 8);
    effectBit = (idType << 24) | ((idType >> 8) << 16) | *(unsigned short *) (pCmd + 6);
    pos.vx = *(unsigned short *) (pCmd + 8);
    pos.vy = *(unsigned short *) (pCmd + 10);
    pos.vz = *(unsigned short *) (pCmd + 12);
    dir.vx = *(unsigned short *) (pCmd + 14);
    dir.vy = *(unsigned short *) (pCmd + 16);
    dir.vz = *(unsigned short *) (pCmd + 18);
    espSpawnEffect(effectBit, (*(unsigned short *) (pCmd + 20) << 16) | pCmd[1], pMat, &pos, &dir);
    pSce->Data = pCmd + 22;
    return 1;
}
