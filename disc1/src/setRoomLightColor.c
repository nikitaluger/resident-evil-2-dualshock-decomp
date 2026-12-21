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

extern ROOM *gCurrentRoom;

/**
 * Scene command that sets one RGB color entry of a room light: pCmd[1] selects the light, pCmd[2] the
 * color slot, and pCmd[3..5] are the R, G and B bytes. Advances the task stream by 6 bytes and returns
 * 1.
 */
int setRoomLightColor(SCE_TASK *pSce) {
    unsigned char *pCmd;
    unsigned char (*pCol)[3];

    pCmd = pSce->Data;
    pCol = &gCurrentRoom->pLight[pCmd[1]].Col[pCmd[2]];
    (*pCol)[0] = pCmd[3];
    (*pCol)[1] = pCmd[4];
    (*pCol)[2] = pCmd[5];
    pSce->Data = pCmd + 6;
    return 1;
}
