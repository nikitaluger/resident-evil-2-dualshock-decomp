extern u8 gMizuDivCoordX0[];
extern u8 gMizuDivCoordZ0[];
extern u8 gMizuDivCoordX1[];
extern u8 gMizuDivCoordZ1[];
extern u8 gMizuDivCoordX2[];
extern u8 gMizuDivCoordZ2[];
extern u8 gMizuDivCoordX3[];
extern u8 gMizuDivCoordZ3[];
extern u8 gRodemBufPtr[];
extern u8 *gScePart;
extern u8 gMizuDivMax;

/**
 * Mizu_div_set: builds a batch of water-surface division primitives. Reads the division count from
 * pSce->Data[1] (Data at +0x1C), allocates 13 rows of two Gouraud-textured quads per division from the
 * shared Rodem work buffer, and fills every quad with texture coordinates scaled from the 13x8
 * Div_prim_coord table plus fixed colour words. Records the primitive base and the division count,
 * advances pSce->Data by two and returns 1, or returns pSce->Data when there is nothing to build.
 */
void *mizuDivSet(void *pSce) {
    u8 *prim;
    s32 uvIndex;
    s32 primNum;
    s32 row;
    s32 divNum;
    u8 *pField;
    u8 *pData;

    pData = *(u8 **)((u8 *)pSce + 0x1C);
    divNum = pData[1];
    gMizuDivMax = divNum;
    if (divNum != 0) {
        u8 **pBufPtr = &gRodemBufPtr;
        pData = *pBufPtr;
        prim = pData;
        gScePart = prim;
        *pBufPtr = prim + (divNum * 0x548);
        do {
            row = 0;
loop_3:
            primNum = 2;
            do { uvIndex = row * 8; } while (0);
            pField = prim + 0x31;
loop_4:
            do {
            do {
                u8 coord;
                *(s32 *)prim = 0x0C000000;
                *(s32 *)(pField - 0x2D) = 0x3E808080;
                *(s8 *)(pField - 0x25) = (s8)((gMizuDivCoordX0[uvIndex] * 0x7F) / 18);
                coord = gMizuDivCoordZ0[uvIndex];
                *(s32 *)(pField - 0x21) = 0x808080;
                *(s8 *)(pField - 0x24) = (s8)(coord * 7);
                *(s8 *)(pField - 0x19) = (s8)((gMizuDivCoordX1[uvIndex] * 0x7F) / 18);
                coord = gMizuDivCoordZ1[uvIndex];
                *(s32 *)(pField - 0x15) = 0x808080;
                *(s8 *)(pField - 0x18) = (s8)(coord * 7);
                *(s8 *)(pField - 0xD) = (s8)((gMizuDivCoordX2[uvIndex] * 0x7F) / 18);
                coord = gMizuDivCoordZ2[uvIndex];
                *(s32 *)(pField - 9) = 0x808080;
                *(s8 *)(pField - 0xC) = (s8)(coord * 7);
                prim += 0x34;
                *(s8 *)(pField - 1) = (s8)((gMizuDivCoordX3[uvIndex] * 0x7F) / 18);
                primNum -= 1;
                *(s8 *)(pField + 0) = (s8)(gMizuDivCoordZ3[uvIndex] * 7);
                pField += 0x34;
            } while (0);
            } while (0);
            if (primNum != 0) {
                goto loop_4;
            }
            row += 1;
            if (row < 0xD) {
                goto loop_3;
            }
            divNum -= 1;
        } while (divNum != 0);
        do { *(u8 **)((u8 *)pSce + 0x1C) += 2; } while (0);
        return (void *)1;
    }
    return pData;
}
