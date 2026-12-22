s32 computeClut(s32 x, s32 y);
s32 loadImage(s16 *rect, s32 data);

/** Uploads a 16-entry CLUT row to VRAM at (x, y) and returns its CLUT id.
 *  Builds a 16x1 RECT, loads the palette data clutData there with loadImage,
 *  then computes the id from the same coordinates. */
s32 loadClutRow(s32 clutData, s32 x, s32 y) {
    s16 clutRect[4];

    clutRect[2] = 16;
    clutRect[0] = x;
    clutRect[1] = y;
    clutRect[3] = 1;
    loadImage(clutRect, clutData);
    return computeClut(x, y) & 0xFFFF;
}
