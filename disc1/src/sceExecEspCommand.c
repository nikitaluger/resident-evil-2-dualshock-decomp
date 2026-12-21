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
void espCall(unsigned int, short, void *, SVECTOR *);

/**
 * Decodes one 16-byte ESP effect command from an SCE task's data stream, spawns the effect with
 * espCall (packed id/type/magnitude word, direction, work matrix and hot-point vector), then advances
 * the stream pointer by one command and reports success.
 */
int sceExecEspCommand(SCE_TASK *pTask) {
    unsigned char *pCmd;
    unsigned int idType;
    int param;
    SVECTOR hotVec;
    void *pMat;

    pCmd = pTask->Data;
    idType = *(unsigned short *) (pCmd + 2);
    param = *(unsigned short *) (pCmd + 4);
    pMat = sceGetWorkMatrix(param & 0xFF, param >> 8);
    param = *(unsigned short *) (pCmd + 6);
    hotVec.vx = *(unsigned short *) (pCmd + 8);
    hotVec.vy = *(unsigned short *) (pCmd + 10);
    hotVec.vz = *(unsigned short *) (pCmd + 12);
    espCall((idType << 24) | ((idType >> 8) << 16) | param, *(short *) (pCmd + 14), pMat, &hotVec);
    pTask->Data = pCmd + 16;
    return 1;
}
