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

extern ROOM *gCurrentRoom;
extern short gCutNo;

/* Executes an SCE light command: writes the 16-bit value at command+2 into component pData[1] of light gCutNo in the current room, then advances the command stream by 4 bytes. */ int sceSetLightComponent(SCE_TASK *task) {
    unsigned char *cmdData;

    cmdData = task->Data;
    gCurrentRoom->pLight[gCutNo].L[cmdData[1]] = *(short *) (cmdData + 2);
    task->Data = cmdData + 4;
    return 1;
}
