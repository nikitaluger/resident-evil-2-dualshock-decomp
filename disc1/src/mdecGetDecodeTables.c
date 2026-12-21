/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 mdecLumaQuantData;
extern s32 mdecChromaQuantData;
extern s32 mdecIdctTable;

/**
 * Fills a caller-supplied buffer with the MDEC decode tables: 16 luma quantization words at +0, 16
 * chroma quantization words at +0x40, and the 32-word IDCT cosine table at +0x80. Returns the buffer
 * pointer.
 */
s32 *mdecGetDecodeTables(s32 *arg0) {
    s32 *srcLuma;
    s32 *srcChroma;
    s32 *srcIdct;
    s32 *dstLuma;
    s32 *dstChroma;
    s32 *dstIdct;
    s32 valueLuma;
    s32 valueChroma;
    s32 valueIdct;
    s32 countLuma;
    s32 countChroma;
    s32 countIdct;

    dstLuma = arg0;
    srcLuma = &mdecLumaQuantData;
    countLuma = 0xF;
    do {
        valueLuma = *srcLuma;
        srcLuma += 1;
        countLuma -= 1;
        *dstLuma = valueLuma;
        dstLuma += 1;
    } while (countLuma != -1);
    dstChroma = (s8 *) arg0 + 0x40;
    srcChroma = &mdecChromaQuantData;
    countChroma = 0xF;
    do {
        valueChroma = *srcChroma;
        srcChroma += 1;
        countChroma -= 1;
        *dstChroma = valueChroma;
        dstChroma += 1;
    } while (countChroma != -1);
    dstIdct = (s8 *) arg0 + 0x80;
    srcIdct = &mdecIdctTable;
    countIdct = 0x1F;
    do {
        valueIdct = *srcIdct;
        srcIdct += 1;
        countIdct -= 1;
        *dstIdct = valueIdct;
        dstIdct += 1;
    } while (countIdct != -1);
    return arg0;
}
