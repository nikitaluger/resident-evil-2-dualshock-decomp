void updateMessageText(s32 *arg0);
void flushMojiQueue(s32 *arg0);
void clearMojiBuffer(void);
extern s32 gMojiDispPtr;
extern u8 gMessageFlags;

/* Runs the message-window transition: updates message text when the message flag is set, then flushes the moji queue and clears the moji buffer. */ void mojiTransMain(void) {
    s32 *pMojiDisp;

    pMojiDisp = &gMojiDispPtr;
    if (gMessageFlags & 0x80) {
        updateMessageText(pMojiDisp);
    }
    flushMojiQueue(pMojiDisp);
    clearMojiBuffer();
}
