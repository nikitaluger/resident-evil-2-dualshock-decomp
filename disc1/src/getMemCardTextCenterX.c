extern s8 gMessGlyphWidths[];
extern char gMemCardText[];
extern u16 gMemCardTextOffsets[];
extern u8 gMemCardTextCodes[];

/**
 * Calculates the centered X position for a memory-card screen message on a 320-pixel-wide screen.
 * Measures the string width using glyph widths (or a fixed width) and returns (320 - width) / 2.
 */
s32 getMemCardTextCenterX(s32 textId, s32 proportional) {
    s32 width;
    u32 codeIndex;
    u8 *pText;
    u8 ch;

    width = 0;
    pText = (u8 *)(gMemCardText + gMemCardTextOffsets[textId]);
    for (;;) {
        ch = *pText;
        if (ch >= 0xEE) {
            for (codeIndex = 0; codeIndex < 6; codeIndex++) {
                if (*pText == gMemCardTextCodes[codeIndex]) {
                    if (codeIndex == 0) {
                        goto end;
                    }
                    pText++;
                    break;
                }
            }
            pText++;
        } else {
            if ((proportional != 0) && (ch < 0x57)) {
                width += gMessGlyphWidths[ch * 2];
            } else {
                width += 0xE;
            }
            pText++;
        }
    }
end:
    return ((0x140 - width) << 15) >> 16;
}
