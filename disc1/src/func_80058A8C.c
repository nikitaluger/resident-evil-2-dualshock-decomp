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
extern short Cut_no;

int func_80058A8C(SCE_TASK *pSce) {
    unsigned char *pData;

    pData = pSce->Data;
    pRoom->pLight[Cut_no].L[pData[1]] = *(short *) (pData + 2);
    pSce->Data = pData + 4;
    return 1;
}
