extern u16 gPldFileIds[];
extern u8 gTimVramXCursor;
extern u8 gTimClutYCursor;
extern u8 gRoomObjects[];
extern s32 D_80198008;
extern s32 D_8019800C;
extern u8 D_80011B28;
void CdRead(u16 arg0, u8 *arg1, s32 arg2, u8 *arg3);
void Mapping_tim(u32 *arg0, s32 arg1);
void DrawSync(s32 arg0);

/**
 * Loads the player PLD model for the status screen, reads its CD file into the work buffer, sets model
 * pointers on the player work, and maps its TIM texture.
 */
void loadPlayerPldModel(register u8 *playerWork) {
    register u8 *loadBuf;
    u8 *dataPtr;
    u32 *modelBase;
    u32 unused_slot[6];
    s32 texFlag;
    s32 headerOffset;

    (void)unused_slot;
    loadBuf = (u8 *)0x80198000;
    CdRead(gPldFileIds[playerWork[8]], loadBuf, 1, &D_80011B28);
    headerOffset = *(s32 *)loadBuf;
    dataPtr = loadBuf + headerOffset;
    texFlag = 1;
    playerWork[0x105] = texFlag;
    playerWork[0x104] = 0x17;
    modelBase = (u32 *)(0x801CD414 + *(s32 *)(headerOffset + 0x80198008));
    *(u32 *)(playerWork + 0x14) = (u32)(modelBase + 3);
    *(u32 *)(playerWork + 0x1C) = (u32)(modelBase + 10);
    gTimClutYCursor = texFlag;
    gTimVramXCursor = 0x17;
    Mapping_tim((u32 *)(loadBuf + *(s32 *)(headerOffset + 0x8019800C)), texFlag);
    DrawSync(0);
}
