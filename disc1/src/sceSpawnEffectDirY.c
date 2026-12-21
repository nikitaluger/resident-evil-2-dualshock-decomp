typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

void *sceGetWorkMatrix(signed char, signed char);
void espSpawnEffectDirY(unsigned int, short, void *, SVECTOR *, SVECTOR *);

/**
 * SCE script command that spawns an ESP effect with an explicit Y direction.
 * Reads effect id/type, matrix selector, position, and direction vectors from
 * the script stream, then advances the stream past the command.
 */
int sceSpawnEffectDirY(SCE_TASK *pSce) {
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
    espSpawnEffectDirY(effectBit, *(short *) (pCmd + 20), pMat, &pos, &dir);
    pSce->Data = pCmd + 22;
    return 1;
}
