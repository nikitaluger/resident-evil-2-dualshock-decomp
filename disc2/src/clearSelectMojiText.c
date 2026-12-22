extern SelectMoji *g_selectMojiWork;

/**
 * Clears the select-screen text grid and colour attributes, then resets the cursor position and colour.
 */
void clearSelectMojiText(void) {
    SelectMoji *moji;
    u8 *text;
    u8 *attr;
    u32 i;

    moji = g_selectMojiWork;
    text = moji->Text;
    attr = moji->Attr;
    for (i = 0; i < 140; i++) {
        *text++ = ' ';
        *attr++ = 0;
    }
    moji->Color = 0;
    moji->Row = 0;
    moji->Col = 0;
}
