s32 computeClut(s32 arg0, s32 arg1);
s32 loadImage(s16 *arg0, s32 arg1);

/**
 * Uploads a 256-entry CLUT to VRAM at the given coordinates and returns the packed CLUT ID.
 */
s32 loadClut(s32 data, s32 x, s32 y) {
    s16 rect[4];

    rect[2] = 0x100;
    rect[0] = x;
    rect[1] = y;
    rect[3] = 1;
    loadImage(rect, data);
    return computeClut(x, y) & 0xFFFF;
}
