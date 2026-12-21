/* identical to func_8003A148 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 drawWindowFrame();
extern u8 gMsgWinAnimDir[];
extern u8 *gMessageWork;

/**
 * Steps the message-window frame animation one frame: expands or contracts the window rectangle from
 * its top-left corner according to gMsgWinAnimDir, drawing it with drawWindowFrame. Returns 1 while
 * the 12-step animation runs and 0 when it completes and resets.
 */
s32 stepMessageFrameAnim(u32 X, u32 Y, u32 W, u32 H) {
    u8 *pMsg;

    pMsg = gMessageWork;
    switch (gMsgWinAnimDir[0]) {
    case 0:
        if (pMsg[0x2DC] < 13) {
            drawWindowFrame(X, Y, X + pMsg[0x2DC] * (W / 12), Y + pMsg[0x2DC] * (H / 12));
            pMsg[0x2DC]++;
            return 1;
        }
        pMsg[0x2DC] = 0;
        gMsgWinAnimDir[0] = 0;
        return 0;
    case 1:
        if (pMsg[0x2DC] >= 13) {
            pMsg[0x2DC] = 0;
            gMsgWinAnimDir[0] = 0;
            return 0;
        }
        drawWindowFrame(X, Y, X + W - pMsg[0x2DC] * W / 12, Y + H - pMsg[0x2DC] * H / 12);
        pMsg[0x2DC]++;
        return 1;
    }
}
