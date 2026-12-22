/* identical to func_80074014 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 g_fileIconSrcTable[];
extern u8 D_800AAF9D[];
extern u8 D_800AAF9E[];
extern u8 D_800AAF9F[];
extern u8 gStatusWork[];
s32 computeClut(s32, s32);

/**
 * Initialises the file-screen sprite primitives: fills the icon primitive bank with the sprite
 * tag/code, colour, CLUT, UV and size fields from the g_fileIconSrcTable tables (6 rows, or 17 when wideList
 * is set), sets up two frame primitives, and stores the file list layout values in gStatusWork.
 */
void initWindowFramePrims(s32 wideList) {
    s32 clut;
    s32 uvOfs;
    s32 pairCount;
    u8 *pFramePrim;
    u8 *pIconPrim;
    u8 *pStatus;
    u8 *pPrim;
    u8 *pFrame;
    s32 frameCount;
    s32 rowCount;
    s32 const4;
    s32 const64;
    s32 const80;
    s32 const5;
    s32 const2A;
    s32 const10;
    s32 const40;

    pFramePrim = (u8 *)0x80198C00;
    pIconPrim = (u8 *)0x80198C80;
    pStatus = gStatusWork;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    rowCount = 6;
    if (wideList != 0) {
        rowCount = 0x11;
    }
    const4 = 4;
    const64 = 0x64;
    const80 = 0x80;
    uvOfs = rowCount * 4;
    do {
        uvOfs -= 4;
        pairCount = 2;
        pPrim = pIconPrim + 0xE;
        do {
            *(u8 *)(pPrim - 0xB) = const4;
            *(u8 *)(pPrim - 7) = const64;
            *(u8 *)(pPrim - 0xA) = const80;
            *(u8 *)(pPrim - 9) = const80;
            *(u8 *)(pPrim - 8) = const80;
            *(u8 *)(pPrim - 2) = g_fileIconSrcTable[uvOfs];
            *(u8 *)(pPrim - 1) = D_800AAF9D[uvOfs];
            pIconPrim += 0x14;
            *(s16 *)(pPrim + 2) = D_800AAF9E[uvOfs];
            pairCount -= 1;
            *(s16 *)(pPrim + 4) = D_800AAF9F[uvOfs];
            *(s16 *)(pPrim + 0) = clut;
            pPrim += 0x14;
        } while (pairCount != 0);
    } while (uvOfs != 0);

    frameCount = 2;
    const5 = 5;
    const2A = 0x2A;
    const10 = 0x10;
    const40 = 0x40;
    pFrame = pFramePrim + 6;
    do {
        frameCount -= 1;
        *(u8 *)(pFrame - 3) = const5;
        *(u8 *)(pFrame + 1) = const2A;
        *(u8 *)(pFrame - 2) = const10;
        *(u8 *)(pFrame - 1) = const40;
        *(u8 *)(pFrame + 0) = const10;
        pFrame += 0x18;
    } while (frameCount != 0);

    *(s16 *)(pStatus + 0x4C) = 7;
    *(s16 *)(pStatus + 0x4E) = 0x4E;
}
