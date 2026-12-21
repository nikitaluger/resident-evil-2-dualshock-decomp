extern s8 gMessGlyphWidths[];
extern char gMemCardText[];
extern char gMemCardTextOffsets[];
extern char gMemCardTextCodes[];

/**
 * Measures the pixel width of memory-card text entry arg0: walks its string from gMemCardText via
 * gMemCardTextOffsets, sums glyph widths from gMessGlyphWidths (0xE for the wide range), skips the
 * control codes listed in gMemCardTextCodes and stops at code 0xFE. Used to lay out the memory-card
 * screen text.
 */
s16 getMemCardTextWidth(s32 textIndex) {
    s32 width;
    u32 codeIndex;
    char *pText;
    u8 ch;

    width = 0;
    pText = *(u16 *)(gMemCardTextOffsets + (textIndex * 2)) + gMemCardText;
    for (;;) {
        ch = *(u8 *)pText;
        if (ch >= 0xEEU) {
            codeIndex = 0;
loop_3:
            if (*(u8 *)pText == *(gMemCardTextCodes + codeIndex)) {
                if (codeIndex == 0) {
                    break;
                }
                pText += 1;
                goto inc_p;
            }
            codeIndex += 1;
            if (codeIndex < 6U) {
                goto loop_3;
            }
inc_p:
            pText += 1;
        } else {
            if (ch < 0x57U) {
                width += *(s8 *)((ch * 2) + gMessGlyphWidths);
            } else {
                width += 0xE;
            }
            pText += 1;
            continue;
        }
    }
    return width;
}
