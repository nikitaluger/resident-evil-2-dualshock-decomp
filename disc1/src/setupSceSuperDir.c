typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x24];
    int wm0;
    int wm1;
    int wm2;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad4[6];
    void *pSuper;
} WORK;

extern unsigned char gIdentityMatrix;

/**
 * Scene opcode handler in gSceneOpcodeTable: resets the task work's super transform to the identity
 * matrix, commits the work matrix translation to the actor position, and applies the X/Y/Z facing
 * direction packed in the command record before advancing the command stream.
 */
int setupSceSuperDir(SCE_TASK *pSce) {
    int Cdir_x;
    int dirY;
    int dirZ;
    WORK *pEm;
    unsigned char *pData;
    int workX;
    int workY;
    int workZ;

    pEm = (WORK *) pSce->pWork;
    pData = pSce->Data;
    workX = pEm->wm0;
    workY = pEm->wm1;
    workZ = pEm->wm2;
    pEm->pSuper = (void *) &gIdentityMatrix;
    pEm->Pos_x = workX;
    pEm->Pos_y = workY;
    pEm->Pos_z = workZ;
    dirY = *(short *) (pData + 4);
    dirZ = *(short *) (pData + 6);
    Cdir_x = *(short *) (pData + 2);
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = dirY;
    pEm->Cdir_z = dirZ;
    pSce->Data = pData + 8;
    return 1;
}
