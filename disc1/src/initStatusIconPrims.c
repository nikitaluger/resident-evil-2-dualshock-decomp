extern u8 gStatusIconU[];
extern u8 gStatusIconV[];
extern u8 gStatusIconW[];
extern u8 gStatusIconH[];
extern u8 gStatus[];
s32 getClut(s32, s32);

/**
 * Builds the status screen's icon sprite list: for each of the 17 icon-table entries it fills two
 * 0x14-byte SPRT-style sprites (color, UV, CLUT and size) in the buffer at 0x8019B280, initialises two
 * 0x18-byte primitives at 0x8019B200, then stores two work words into gStatus.
 */
void initStatusIconPrims(void) {
    s32 clut;
    s32 iconOfs;
    s32 sprtPair;
    u8 *pSprt;
    u8 *pPrim;
    u8 *pStatus;
    u8 *pEntry;
    u8 *pPrimEntry;
    s32 primCount;
    s32 sprtLen;
    s32 sprtCode;
    s32 sprtColor;
    s32 primLen;
    s32 primCode;
    s32 primColor;

    pPrim = (u8 *)0x8019B200;
    pSprt = (u8 *)0x8019B280;
    pStatus = gStatus;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    sprtLen = 4;
    sprtCode = 0x64;
    sprtColor = 0x80;
    iconOfs = 0x44;
    do {
        iconOfs -= 4;
        sprtPair = 2;
        pEntry = pSprt + 0xE;
    loop_2:
        *(u8 *)(pEntry - 0xB) = sprtLen;
        *(u8 *)(pEntry - 7) = sprtCode;
        *(u8 *)(pEntry - 0xA) = sprtColor;
        *(u8 *)(pEntry - 9) = sprtColor;
        *(u8 *)(pEntry - 8) = sprtColor;
        *(u8 *)(pEntry - 2) = gStatusIconU[iconOfs];
        *(u8 *)(pEntry - 1) = gStatusIconV[iconOfs];
        pSprt += 0x14;
        *(s16 *)(pEntry + 2) = gStatusIconW[iconOfs];
        sprtPair -= 1;
        *(s16 *)(pEntry + 4) = gStatusIconH[iconOfs];
        *(s16 *)(pEntry + 0) = clut;
        pEntry += 0x14;
        if (sprtPair != 0) {
            goto loop_2;
        }
    } while (iconOfs != 0);

    primCount = 2;
    primLen = 5;
    primCode = 0x2A;
    primColor = 0x10;
    pPrimEntry = pPrim + 6;
    do {
        primCount -= 1;
        *(u8 *)(pPrimEntry - 3) = primLen;
        *(u8 *)(pPrimEntry + 1) = primCode;
        *(u8 *)(pPrimEntry - 2) = primColor;
        *(u8 *)(pPrimEntry - 1) = primColor;
        *(u8 *)(pPrimEntry + 0) = primColor;
        pPrimEntry += 0x18;
    } while (primCount != 0);

    *(s16 *)(pStatus + 0x38) = 7;
    *(s16 *)(pStatus + 0x3A) = 0xAA;
}
