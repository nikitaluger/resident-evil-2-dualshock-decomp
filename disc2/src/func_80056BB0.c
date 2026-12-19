/* identical to func_80056BD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad0[0x1C];
    unsigned char *Data;
    unsigned char pad20[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad0[4];
    unsigned char Routine_b4;
    unsigned char Routine_b5;
    unsigned short pad6;
    unsigned char Kind;
    unsigned char pad9[0x1C4 - 9];
    unsigned short f1C4;
    unsigned short f1C6;
    unsigned char pad1C8[3];
    unsigned char f1CB;
    unsigned short Sce_flg;
    unsigned char pad1CE[6];
    unsigned short Sce_free0;
    unsigned short Sce_free1;
    unsigned short f1D8;
    unsigned short f1DA;
} WORK;

typedef struct {
    unsigned char v;
    unsigned char pad;
} TblEnt;

extern TblEnt D_800A7925[];
extern TblEnt D_800A7965[];
extern TblEnt D_800A79A5[];
extern TblEnt D_800A79E5[];
extern TblEnt D_800A7A25[];

int func_80056BB0(SCE_TASK *pSce) {
    unsigned char *pData;
    WORK *pEm;
    unsigned int Mode;
    unsigned int Kind;

    pData = pSce->Data;
    pEm = (WORK *) pSce->pWork;
    Kind = pEm->Kind;
    Mode = pData[2];
    if (!(pEm->Sce_flg & 4) || pEm->Routine_b5 != Mode) {
        *(unsigned int *) &pEm->Routine_b4 = (Mode << 8) | 4;
    }
    if (Kind < 0x10) {
        switch (Mode) {
        case 4:
        case 0x12:
            pEm->Sce_free0 = D_800A7925[Kind + 0x10].v;
            break;
        case 5:
            pEm->Sce_free0 = D_800A7A25[Kind + 0x10].v;
            break;
        case 7:
            pEm->Sce_free0 = D_800A7965[Kind + 0x10].v;
            break;
        case 8:
            pEm->Sce_free0 = D_800A79E5[Kind + 0x10].v;
            break;
        case 9:
            pEm->Sce_free0 = D_800A79A5[Kind + 0x10].v;
            break;
        }
    } else {
        switch (Mode) {
        case 4:
        case 0x12:
            pEm->Sce_free0 = D_800A7925[Kind - 0x40].v;
            break;
        case 5:
            pEm->Sce_free0 = D_800A7A25[Kind - 0x40].v;
            break;
        case 7:
            pEm->Sce_free0 = D_800A7965[Kind - 0x40].v;
            break;
        case 8:
            pEm->Sce_free0 = D_800A79E5[Kind - 0x40].v;
            break;
        case 9:
            pEm->Sce_free0 = D_800A79A5[Kind - 0x40].v;
            break;
        }
    }
    pEm->f1CB = pData[3];
    pEm->Sce_flg = 0;
    pEm->Sce_free1 = 0;
    pEm->f1C4 = *(unsigned short *) (pData + 4);
    pEm->f1C6 = *(unsigned short *) (pData + 6);
    pEm->f1D8 = pEm->f1C4;
    pEm->f1DA = pEm->f1C6;
    pSce->Data = pData + 8;
    return 1;
}
