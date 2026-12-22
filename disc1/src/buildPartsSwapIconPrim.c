extern s32 gPartsSwapIconPrim[];
extern u8 gCbufId[];
void buildMoveImagePrim(s32 *arg0, s16 *arg1, s32 arg2, s32 arg3);
/**
 * Builds and links a sprite primitive for the parts-swap icon when the work object's 0x100 flag is set,
 * then clears that flag.
 */
void buildPartsSwapIconPrim(u8 *work) {
    s16 rect[4];
    s32 *otEntry;
    s32 *prim;
    s32 uBase;
    u16 flags;
    u32 icon;
    s32 vOffset;
    s32 tagWord;
    prim = gPartsSwapIconPrim;
    flags = *(u16 *)(work + 0x10E);
    if (flags & 0x100) {
        icon = work[0x104];
        *(u16 *)(work + 0x10E) = flags & 0xFEFF;
        vOffset = 0;
        if (icon >= 0x10) {
            icon -= 0x10;
            vOffset = 0x100;
        }
        uBase = icon << 6;
        rect[0] = uBase + 0x80;
        rect[2] = 0x40;
        rect[1] = vOffset;
        rect[3] = 0x100;
        buildMoveImagePrim(prim, rect, uBase + 0x40, vOffset);
        otEntry = (s32 *)((gCbufId[0] << 6) + (&gCbufId[0] - 0x3B0));
        tagWord = prim[0];
        tagWord &= 0xFF000000;
        prim[0] = tagWord | (*otEntry & 0xFFFFFF);
        *otEntry = (*otEntry & 0xFF000000) | ((s32)prim & 0xFFFFFF);
    }
}
