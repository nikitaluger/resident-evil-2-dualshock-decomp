/* identical to func_80058BFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x22];
    short L[3];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *D_800CE2DC;

int func_80058BD4(SCE_TASK *pSce) {
    unsigned char *pData;

    pData = pSce->Data;
    D_800CE2DC->pLight[pData[2]].L[pData[3]] = *(unsigned short *) (pData + 4);
    pSce->Data = pData + 6;
    return 1;
}
