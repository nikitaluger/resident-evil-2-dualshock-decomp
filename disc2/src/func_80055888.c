/* identical to func_800558B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_80055888(SCE_TASK *pSce) {
    int Cdir_x;
    int Dir_y_s;
    int Dir_z_s;
    WORK *pEm;
    unsigned char *pData;
    int Wm_x;
    int Wm_y;
    int Wm_z;

    pEm = (WORK *) pSce->pWork;
    pData = pSce->Data;
    Wm_x = pEm->wm0;
    Wm_y = pEm->wm1;
    Wm_z = pEm->wm2;
    pEm->pSuper = (void *) &gIdentityMatrix;
    pEm->Pos_x = Wm_x;
    pEm->Pos_y = Wm_y;
    pEm->Pos_z = Wm_z;
    Dir_y_s = *(short *) (pData + 4);
    Dir_z_s = *(short *) (pData + 6);
    Cdir_x = *(short *) (pData + 2);
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = Dir_y_s;
    pEm->Cdir_z = Dir_z_s;
    pSce->Data = pData + 8;
    return 1;
}
