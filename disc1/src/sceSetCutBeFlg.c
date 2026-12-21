typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Be_flg;
    unsigned char pad1;
    unsigned char Fcut;
    unsigned char pad3[0x11];
} VCUT;

typedef struct {
    unsigned char pad[0x28];
    VCUT *pVcut;
} ROOM;

extern ROOM *gCurrentRoom;

/* Scene command handler: finds the VCUT entry whose Fcut matches cmd->Data[1], then sets that entry's Be_flg to cmd->Data[3] at an offset of cmd->Data[2] entries, and advances cmd->Data by 4. Returns 1. */ int sceSetCutBeFlg(SCE_TASK *cmd) {
    unsigned int cutId;
    unsigned int beFlag;
    VCUT *pCut;

    pCut = gCurrentRoom->pVcut;
    cutId = cmd->Data[1];
    while (pCut->Fcut != cutId) {
        pCut++;
    }
    cutId = cmd->Data[2];
    beFlag = cmd->Data[3];
    pCut += cutId;
    pCut->Be_flg = beFlag;
    cmd->Data += 4;
    return 1;
}
