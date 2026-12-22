/* identical to func_8008FC1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Builds a DR_MOVE GPU primitive that copies a VRAM rectangle to a destination position. Disables the
 * packet (zero word count) when the source width or height is zero.
 */
void buildDrMovePrim(u8 *prim, u8 *rect, s32 dstX, s32 dstY) {
    s32 srcXY;
    s8 wordCount;

    wordCount = 5;
    if ((*(s16 *)(rect + 4) == 0) || (*(s16 *)(rect + 6) == 0)) {
        wordCount = 0;
    }
    *(s32 *)(prim + 4) = 0x01000000;
    *(s32 *)(prim + 8) = 0x80000000;
    *(s8 *)(prim + 3) = wordCount;
    srcXY = *(s32 *)rect;
    *(s32 *)(prim + 0x10) = (dstY << 0x10) | (dstX & 0xFFFF);
    *(s32 *)(prim + 0xC) = srcXY;
    *(s32 *)(prim + 0x14) = *(s32 *)(rect + 4);
}
