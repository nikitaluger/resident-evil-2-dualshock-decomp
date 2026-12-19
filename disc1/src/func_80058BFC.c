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

extern ROOM *pRoom;

int func_80058BFC(SCE_TASK *pSce) {
    unsigned char *pData;

    pData = pSce->Data;
    pRoom->pLight[pData[2]].L[pData[3]] = *(unsigned short *) (pData + 4);
    pSce->Data = pData + 6;
    return 1;
}
