/* identical to func_80054A14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Be_flg;
    unsigned char pad1;
    unsigned char Fcut;
    unsigned char pad3[0x11];
} VCUT;

typedef struct {
    unsigned char pad[0x28];
    VCUT *pVcut;
} ROOM;

extern ROOM *D_800CE2DC;

int func_800549EC(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Be_val;
    VCUT *pCcut;

    pCcut = D_800CE2DC->pVcut;
    D0 = pSce->Data[1];
    while (pCcut->Fcut != D0) {
        pCcut++;
    }
    D0 = pSce->Data[2];
    Be_val = pSce->Data[3];
    pCcut += D0;
    pCcut->Be_flg = Be_val;
    pSce->Data += 4;
    return 1;
}
