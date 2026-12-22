/* identical to func_8002FA28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void formatMojiText(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/**
 * Draws formatted moji text by packing the color and attribute flags into
 * formatMojiText's attr word and passing the text argument pointer.
 */
void drawMojiText(s32 x, s32 y, s32 color, s32 attr, s32 text) {
    color <<= 4;
    attr |= 0x200;
    formatMojiText(x, y, color | attr, &text);
}
