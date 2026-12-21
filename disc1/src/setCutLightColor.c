typedef struct {
    u8 pad[4];
    u8 Col[8][3];
    u8 rest[0xC];
} LIGHT;

typedef struct {
    u8 pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *gCurrentRoom;
extern s16 gCutNo;

/**
 * SCE light command: sets one RGB entry of the room light used by the current cut.
 * pCmd[1] selects the color entry and pCmd[2..4] are R, G and B; the 6-byte command
 * is consumed from the task stream and 1 is returned.
 */
s32 setCutLightColor(SceCmdStream *pTask) {
    u8 *pCmd;
    u8 (*pColor)[3];

    pCmd = pTask->Data;
    pColor = &gCurrentRoom->pLight[gCutNo].Col[pCmd[1]];
    (*pColor)[0] = pCmd[2];
    (*pColor)[1] = pCmd[3];
    (*pColor)[2] = pCmd[4];
    pTask->Data = pCmd + 6;
    return 1;
}
