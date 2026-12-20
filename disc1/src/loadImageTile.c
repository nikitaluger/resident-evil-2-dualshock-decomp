void LoadImage(s16 *, s32);
void DrawSync(s32);

/**
 * Uploads 20x30 image tiles to VRAM: it derives the source rectangle from the tile index (3 tiles per
 * row), loads it to vramAddr, and for image ids 0xE-0x12 also loads the next tile and a second buffer
 * at vramAddr + 0x19320.
 */
void loadImageTile(u32 tileNo, u32 imageId, s32 vramAddr) {
    s16 sp10[4];
    u32 row;

    sp10[2] = 0x14;
    sp10[3] = 0x1E;
    row = tileNo / 3;
    sp10[0] = (((tileNo % 3) * 0x28 - 0x80) >> 1) + 0x200;
    sp10[1] = row * 0x1E + 0x100;
    LoadImage(sp10, vramAddr);
    DrawSync(0);
    if (imageId != 0x13 && imageId - 0xE < 6) {
        row = (tileNo + 1) / 3;
        sp10[0] = ((((tileNo + 1) % 3) * 0x28 - 0x80) >> 1) + 0x200;
        sp10[1] = row * 0x1E + 0x100;
        LoadImage(sp10, vramAddr);
        DrawSync(0);
        LoadImage(sp10, vramAddr + 0x19320);
        DrawSync(0);
    }
}
