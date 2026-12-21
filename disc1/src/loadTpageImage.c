s32 getClut(s32 arg0, s32 arg1);
s32 LoadImage(s16 *arg0, s32 arg1);

s32 loadTpageImage(s32 pImage, s32 x, s32 y) {
    s16 rect[4];

    rect[2] = 16;
    rect[0] = x;
    rect[1] = y;
    rect[3] = 1;
    LoadImage(rect, pImage);
    return getClut(x, y) & 0xFFFF;
}
