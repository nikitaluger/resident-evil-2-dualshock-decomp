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

extern ROOM *pRoom;

int func_80054A14(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Be_val;
    VCUT *pCcut;

    pCcut = pRoom->pVcut;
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
