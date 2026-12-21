/* identical to getMessageWidth in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 gMojiPropWidth[];
extern char gCardMesData[];
extern char gCardMesOfs[];
extern char gCardMesControlCodes[];

/**
 * Returns the pixel width of a card/message string by scanning its characters and summing proportional
 * glyph widths until a terminator control code.
 */
s16 getMessageWidth(s32 msgId) {
    s32 width;
    u32 codeIdx;
    char *p;
    u8 ch;

    width = 0;
    p = *(u16 *)(gCardMesOfs + (msgId * 2)) + gCardMesData;
    for (;;) {
        ch = *(u8 *)p;
        if (ch >= 0xEEU) {
            codeIdx = 0;
loop_3:
            if (*(u8 *)p == *(gCardMesControlCodes + codeIdx)) {
                if (codeIdx == 0) {
                    break;
                }
                p += 1;
                goto inc_p;
            }
            codeIdx += 1;
            if (codeIdx < 6U) {
                goto loop_3;
            }
inc_p:
            p += 1;
        } else {
            if (ch < 0x57U) {
                width += *(s8 *)((ch * 2) + gMojiPropWidth);
            } else {
                width += 0xE;
            }
            p += 1;
            continue;
        }
    }
    return width;
}
