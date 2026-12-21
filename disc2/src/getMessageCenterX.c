/* identical to func_801BFD9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 gMojiPropWidth[];
extern char gCardMesData[];
extern u16 gCardMesOfs[];
extern u8 gCardMesControlCodes[];

/** Returns the X position that centers a card/message string on a 320-pixel screen, optionally using proportional glyph widths. */
s32 getMessageCenterX(s32 messageIndex, s32 proportional) {
    s32 width;
    u32 i;
    u8 *ch;
    u8 code;

    width = 0;
    ch = (u8 *)(gCardMesData + gCardMesOfs[messageIndex]);
    for (;;) {
        code = *ch;
        if (code >= 0xEE) {
            for (i = 0; i < 6; i++) {
                if (*ch == gCardMesControlCodes[i]) {
                    if (i == 0) {
                        goto end;
                    }
                    ch++;
                    break;
                }
            }
            ch++;
        } else {
            if ((proportional != 0) && (code < 0x57)) {
                width += gMojiPropWidth[code * 2];
            } else {
                width += 0xE;
            }
            ch++;
        }
    }
end:
    return ((0x140 - width) << 15) >> 16;
}
