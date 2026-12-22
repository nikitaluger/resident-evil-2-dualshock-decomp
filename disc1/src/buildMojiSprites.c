typedef struct {
    u32 tag;
    u32 code;
    u32 pad;
} DR_MODE;

typedef struct {
    u32 tag;
    u32 col;
    s16 x0, y0;
    u16 u0, v0;
    s16 w, h;
} SPRT;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd;
    s16 x0, y0;
    u16 u0, v0;
} SPRT_8;

typedef struct {
    DR_MODE Moji_mode[2][16];
    SPRT Prim_sprt[2][256];
    SPRT_8 Prim_sprt_8[2][384];
    SPRT *pSprt_keep;
    SPRT_8 *pSprt_8_keep;
    u8 Moji_buff[768];
    u8 *pBuff_ptr;
} MOJIDISP;

extern u8 gCbufId;
extern MOJIDISP gMojiDispPtr;
extern s8 gMessKerningTbl[];
extern s8 gMessGlyphWidths[];

/**
 * Renders one line of the proportional moji string as SPRT font primitives: looks up each glyph's cell
 * in the font texture and its proportional advance from the width table, chains the sprites into the
 * text display list, and returns the buffer pointer advanced past the string terminator.
 */
u8 *buildMojiSprites(u8 *pStr, u32 penX, MOJIDISP *pMoji) {
    s32 slot;
    s32 modeIdx;
    s32 advance;
    u32 *pLink;
    s32 glyphIndex;
    s32 propOfs;
    u32 spriteCode;
    u32 mojiBack;
    u32 clutBase;
    u32 keepTag;
    u32 propFlag;
    u32 word;
    SPRT *pPrim;
    SPRT *pPrimLimit;

    pPrim = gMojiDispPtr.pSprt_keep;
    pPrimLimit = gMojiDispPtr.Prim_sprt[gCbufId] + 256;

    if (pPrim == pPrimLimit) {
        return pMoji->pBuff_ptr;
    }

    word = *(u16 *)pStr;
    slot = word & 0x07;
    modeIdx = slot << 1;
    mojiBack = (word >> 8) & 1;
    propFlag = word & 0x4000;
    clutBase = (((((word & 0xF0) >> 3) + (u16)(mojiBack + 0x1E0)) << 6) | 0x10) << 16;

    pStr += 2;
    pLink = (u32 *)&pMoji->Moji_mode[gCbufId][modeIdx];
    keepTag = *pLink;
    mojiBack <<= 25;
    spriteCode = mojiBack | 0x64808080;

    do {
        advance = 14;
        if (*pStr != ' ') {
            if (propFlag) {
                glyphIndex = *pStr - 36;
                if ((u32)glyphIndex < 87) {
                    propOfs = glyphIndex << 1;
                    propOfs |= propOfs & 3;
                    penX -= (s8)gMessKerningTbl[propOfs];
                    advance = (s8)gMessGlyphWidths[propOfs] + (s8)gMessKerningTbl[propOfs];
                }
            }
            *(u32 *)&pPrim->col = spriteCode;
            *(u32 *)&pPrim->x0 = penX;
            *(u32 *)&pPrim->u0 = (((*pStr % 18) * 14) + ((((*pStr / 18) * 14) << 8))) + clutBase;
            *(u32 *)&pPrim->w = 0x000E000E;
            *pLink = (*pLink & 0xFF000000) | ((u32)pPrim & 0xFFFFFF);
            pLink = (u32 *)pPrim;
            pPrim++;
            if (pPrim == pPrimLimit) {
                break;
            }
            pStr++;
        } else {
            if (propFlag) {
                penX -= (s8)gMessKerningTbl[0];
                advance = (s8)gMessKerningTbl[1] + (s8)gMessKerningTbl[0];
            }
            pStr++;
        }
        penX += advance;
    } while (*pStr);

    *pLink = (*pLink & 0xFF000000) | (keepTag & 0xFFFFFF);
    gMojiDispPtr.pSprt_keep = pPrim;
    return (u8 *)(((u32)pStr + 2) >> 1 << 1);
}
