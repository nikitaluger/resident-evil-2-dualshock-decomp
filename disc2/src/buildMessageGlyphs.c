/* identical to buildMessageGlyphs in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 getTPage(s32, s32, s32, s32);
s32 computeClut(s32, s32);
void prepareSpritePrimitive(s32);
s32 loadSelectSpritePrimitive(s32);
s32 getSelectSpritePrimitive(s32);
s32 setupGpuPrimitive(s32, s32);
extern void *gResDataPtr[];
extern u8 D_800EAE08;

typedef struct {
    s32 w0;
    s32 *pA;
    s32 *pB;
    s32 *pC;
    s32 *pD;
    s32 w5;
    s32 vals[8];
} S1BD38Loc;

/**
 * Builds the glyph sprites for a message string: for each pending character code it lays the glyph out
 * in the font texture (wrapping to the next atlas row when the line is full), moves the glyph image
 * into VRAM, and stores the glyph's CLUT/TPage and UV offset in its sprite record. Stops at the 0xFF
 * end code.
 */
void buildMessageGlyphs(s32 *srcTail, s32 glyphBase) {
    S1BD38Loc layout;
    s32 *src;
    s32 *dst;
    u8 *uvPtr;
    s32 penX;
    s32 vramY;
    s32 row;
    u32 i;
    u8 *charIdPtr;
    s32 value;
    void *pSprite;
    s32 *layoutPtr;

    src = srcTail;
    i = 0;
    dst = (s32 *)&layout;
    do {
        src -= 1;
        i += 1;
        value = glyphBase + *src;
        dst[6] = value;
        dst += 1;
    } while (i < 8U);

    row = 0xF;
    penX = 0;
    vramY = 0x1E0;
    i = 0;
    layoutPtr = (s32 *)&layout;
    charIdPtr = &D_800EAE08;

    while (i < 8U) {
        if (*charIdPtr == 0xFF) {
            break;
        }
        loadSelectSpritePrimitive(layoutPtr[i + 6]);
        getSelectSpritePrimitive((s32)layoutPtr);
        if ((u32)(penX + *(s16 *)((u8 *)layout.pC + 6)) >= 0x101U) {
            row -= 1;
            penX = 0;
        }
        *(s32 *)layout.pC = (penX << 0x10) + (row << 6);
        setupGpuPrimitive((s32)layout.pC, (s32)layout.pD);
        prepareSpritePrimitive(0);
        if (layout.pB != 0) {
            *layout.pA = (vramY << 0x10) + 0x120;
            setupGpuPrimitive((s32)layout.pA, (s32)layout.pB);
            prepareSpritePrimitive(0);
        }
        pSprite = gResDataPtr[*charIdPtr];
        *(s16 *)((u8 *)pSprite + 4) = computeClut(0x120, vramY);
        *(s8 *)((u8 *)pSprite + 6) = getTPage(0, 0, *(s16 *)layout.pC, *((s16 *)layout.pC + 1));
        value = *(u16 *)((u8 *)pSprite + 2);
        uvPtr = (u8 *)((*(u16 *)pSprite * 8) + (s32)pSprite + 9);
        do {
            value -= 1;
            *uvPtr += penX;
            uvPtr += 4;
        } while (value != 0);
        charIdPtr += 1;
        i += 1;
        penX += *(s16 *)((u8 *)layout.pC + 6);
        vramY += *(s16 *)((u8 *)layout.pA + 6);
    }
}
