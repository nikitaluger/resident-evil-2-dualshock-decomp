typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

void initMessageSpriteRecord(void *, void *);
M2C_UNK taskSleep(M2C_UNK);
s32 stepMessageFrameAnim(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK clearMessageText();
M2C_UNK buildMessageSprites(M2C_UNK);
M2C_UNK soundEffect(M2C_UNK, M2C_UNK);
extern M2C_UNK gMsgWinSpriteInitTbl;
extern u8 gCurCutId[];
extern s8 gMsgWinAnimDir;
extern s8 gStatusScreenBgFlag;
extern s8 gBgChangeFlag;
extern void *gMessageWork;

/**
 * Initialises the message window: turns off the status-screen background,
 * clears the text buffer, fills all 364 character sprite records from the
 * default table at gMsgWinSpriteInitTbl, resets the window state, requests background
 * bgNo and, when animate is non-zero, plays the window sound and steps the
 * opening animation to completion.
 */
void openMessageWindow(s32 bgNo, s32 animate) {
    M2C_UNK *pInitRecord;
    s32 spriteOffset;
    u32 spriteIndex;
    void *pMsgWork;

    pMsgWork = gMessageWork;
    gStatusScreenBgFlag = 0;
    clearMessageText();
    spriteIndex = 0;
    pInitRecord = &gMsgWinSpriteInitTbl;
    spriteOffset = 0x300;
    do {
        initMessageSpriteRecord(pMsgWork + spriteOffset, pInitRecord);
        pInitRecord += 4;
        spriteIndex += 1;
        spriteOffset += 0x10;
    } while (spriteIndex < 0x16CU);
    M2C_FIELD(pMsgWork, s8 *, 0x2DA) = 0x40;
    M2C_FIELD(pMsgWork, s8 *, 3) = 0;
    M2C_FIELD(pMsgWork, s8 *, 2) = 0;
    M2C_FIELD(pMsgWork, s8 *, 0x2D5) = 0;
    M2C_FIELD(pMsgWork, s8 *, 0x2D8) = 0;
    M2C_FIELD(pMsgWork, s8 *, 0x2DB) = 4;
    M2C_FIELD(pMsgWork, s8 *, 0x2DC) = 0;
    M2C_FIELD(pMsgWork, u8 *, 0x2DD) = (u8) gCurCutId[0];
    gCurCutId[0] = bgNo;
    gBgChangeFlag = 1;
    taskSleep(1);
    if (animate != 0) {
        soundEffect(0x02060000, 0);
        gMsgWinAnimDir = 0;
loop_4:
        if (stepMessageFrameAnim(0xC, 0xA, 0xFC, 0x8B) != 0) {
            buildMessageSprites(0x16C);
            taskSleep(1);
            goto loop_4;
        }
    }
}
