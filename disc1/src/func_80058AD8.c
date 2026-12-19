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

extern ROOM *pRoom;
extern short gCutNo;

int func_80058AD8(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned char (*pCol)[3];

    pData = pSce->Data;
    pCol = &pRoom->pLight[gCutNo].Col[pData[1]];
    (*pCol)[0] = pData[2];
    (*pCol)[1] = pData[3];
    (*pCol)[2] = pData[4];
    pSce->Data = pData + 6;
    return 1;
}
