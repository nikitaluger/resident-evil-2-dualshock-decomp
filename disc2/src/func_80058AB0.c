/* identical to func_80058AD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[4];
    unsigned char Col[8][3];
    unsigned char rest[0xC];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern ROOM *D_800CE2DC;
extern short D_800D47D8;

int func_80058AB0(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned char (*pCol)[3];

    pData = pSce->Data;
    pCol = &D_800CE2DC->pLight[D_800D47D8].Col[pData[1]];
    (*pCol)[0] = pData[2];
    (*pCol)[1] = pData[3];
    (*pCol)[2] = pData[4];
    pSce->Data = pData + 6;
    return 1;
}
