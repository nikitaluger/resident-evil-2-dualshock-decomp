s32 soundEffect(u32 arg0, u32 arg1);
extern SelectMoji *g_selectMojiWork;

/**
 * Decodes the select-screen description string into the moji glyph buffer, honouring the
 * game's inline control codes: ']' starts a new line, '[' followed by three digits pauses
 * for that many frames, '|' followed by a digit sets the colour attribute, and every other
 * character is stored with the current attribute. With a non-zero delay only one visible
 * character is decoded per call; returns 1 once the terminating NUL has been consumed.
 */
u32 updateSelectMojiText(u32 delay, u8 *str, u32 *done) {
    u8 *pDst;
    u8 wroteChar;
    SelectMoji *pMoji = g_selectMojiWork;

    if (*done != 0) {
        return 0;
    }
    if (pMoji->pStr != str) {
        pMoji->pStr = str;
        pMoji->pCur = str;
        pMoji->Wait = 1;
    }
    if (--pMoji->Wait != 0) {
        return 0;
    }
    pMoji->Wait = (u8)delay;
    wroteChar = 0;
    while (*pMoji->pCur != 0) {
        switch (*pMoji->pCur) {
        case 0x5D: /* ']' - start a new line */
            pMoji->Col = 0;
            pMoji->Row++;
            break;
        case 0x5B: /* '[' - pause for the three-digit frame count that follows */
            pMoji->Wait = (*++pMoji->pCur - 0x30) * 100;
            pMoji->Wait += (*++pMoji->pCur - 0x30) * 10;
            pMoji->Wait += *++pMoji->pCur - 0x30;
            pMoji->pCur++;
            return 0;
        case 0x7C: /* '|' - set the colour attribute */
            pMoji->Color = *++pMoji->pCur - 0x30;
            break;
        default:
            wroteChar = 1;
            pDst = (u8 *)pMoji + 4 + pMoji->Row * 0x14 + pMoji->Col;
            *pDst = *pMoji->pCur;
            pDst = (u8 *)pMoji + 0x90 + pMoji->Row * 0x14 + pMoji->Col;
            *pDst = pMoji->Color;
            pMoji->Blink = 0x10;
            pMoji->Col++;
            break;
        }
        if (pMoji->Col >= 0x14) {
            pMoji->Col = 0;
            pMoji->Row++;
        }
        soundEffect(0x04100000, 0);
        pMoji->pCur++;
        if ((delay != 0) && (wroteChar != 0)) {
            return 0;
        }
    }
    pMoji->pStr = NULL;
    *done = 1;
    return 1;
}
