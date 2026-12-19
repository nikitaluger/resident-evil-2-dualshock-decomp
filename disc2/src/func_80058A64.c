/* identical to func_80058A8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern short D_800D47D8;

int func_80058A64(SCE_TASK *pSce) {
    unsigned char *pData;

    pData = pSce->Data;
    D_800CE2DC->pLight[D_800D47D8].L[pData[1]] = *(short *) (pData + 2);
    pSce->Data = pData + 4;
    return 1;
}
