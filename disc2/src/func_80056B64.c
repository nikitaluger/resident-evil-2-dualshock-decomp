/* identical to func_80056B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_80056B64(SCE_TASK *pSce) {
    unsigned char *pData;
    WORK *pEm;
    unsigned int Move_no;
    unsigned short Flg;
    unsigned int Mode;

    pData = pSce->Data;
    pEm = (WORK *) pSce->pWork;
    Move_no = pData[2];
    Flg = pData[3];
    Mode = pData[1];
    pEm->Move_cnt = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    *(unsigned int *) &pEm->Routine_word = (Mode << 8) | 4;
    pEm->Move_no = Move_no;
    pEm->Sce_flg = Flg;
    pSce->Data += 4;
    return 1;
}
