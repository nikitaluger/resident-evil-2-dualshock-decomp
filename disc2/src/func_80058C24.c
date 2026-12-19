/* identical to func_80058C4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[4];
    unsigned char Col[8][3];
    unsigned char rest[0xC];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *D_800CE2DC;

int func_80058C24(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned char (*pCol)[3];

    pData = pSce->Data;
    pCol = &D_800CE2DC->pLight[pData[1]].Col[pData[2]];
    (*pCol)[0] = pData[3];
    (*pCol)[1] = pData[4];
    (*pCol)[2] = pData[5];
    pSce->Data = pData + 6;
    return 1;
}
