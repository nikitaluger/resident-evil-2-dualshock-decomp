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

extern u8 gDrawBufferId;
extern MOJIDISP gCharDisp;
extern s8 gMojiPropBearing[];
extern s8 gMojiPropWidth[];

/**
 * Decodes one moji control string into SPRT sprites for the current display
 * buffer and chains them into the text ordering table, advancing each glyph
 * by its proportional-font metrics. Returns the next control string pointer,
 * rounded up to a halfword.
 */
u8 *buildMojiSprites(u8 *pChars, u32 x, MOJIDISP *pMojiDisp) {
    s32 palIndex;
    s32 modeOfs;
    s32 advance;
    u32 *pPrevPrim;
    s32 glyphIndex;
    s32 propOfs;
    u32 spriteCode;
    u32 backFlag;
    u32 clut;
    u32 keepTag;
    u32 propFlag;
    u32 charInfo;
    SPRT *pSprt;
    SPRT *pSprtLimit;

    pSprt = gCharDisp.pSprt_keep;
    pSprtLimit = gCharDisp.Prim_sprt[gDrawBufferId] + 256;

    if (pSprt == pSprtLimit) {
        return pMojiDisp->pBuff_ptr;
    }

    charInfo = *(u16 *)pChars;
    palIndex = charInfo & 0x07;
    modeOfs = palIndex << 1;
    backFlag = (charInfo >> 8) & 1;
    propFlag = charInfo & 0x4000;
    clut = (((((charInfo & 0xF0) >> 3) + (u16)(backFlag + 0x1E0)) << 6) | 0x10) << 16;

    pChars += 2;
    pPrevPrim = (u32 *)&pMojiDisp->Moji_mode[gDrawBufferId][modeOfs];
    keepTag = *pPrevPrim;
    backFlag <<= 25;
    spriteCode = backFlag | 0x64808080;

    do {
        advance = 14;
        if (*pChars != ' ') {
            if (propFlag) {
                glyphIndex = *pChars - 36;
                if ((u32)glyphIndex < 87) {
                    propOfs = glyphIndex << 1;
                    propOfs |= propOfs & 3;
                    x -= (s8)gMojiPropBearing[propOfs];
                    advance = (s8)gMojiPropWidth[propOfs] + (s8)gMojiPropBearing[propOfs];
                }
            }
            *(u32 *)&pSprt->col = spriteCode;
            *(u32 *)&pSprt->x0 = x;
            *(u32 *)&pSprt->u0 = (((*pChars % 18) * 14) + ((((*pChars / 18) * 14) << 8))) + clut;
            *(u32 *)&pSprt->w = 0x000E000E;
            *pPrevPrim = (*pPrevPrim & 0xFF000000) | ((u32)pSprt & 0xFFFFFF);
            pPrevPrim = (u32 *)pSprt;
            pSprt++;
            if (pSprt == pSprtLimit) {
                break;
            }
            pChars++;
        } else {
            if (propFlag) {
                x -= (s8)gMojiPropBearing[0];
                advance = (s8)gMojiPropBearing[1] + (s8)gMojiPropBearing[0];
            }
            pChars++;
        }
        x += advance;
    } while (*pChars);

    *pPrevPrim = (*pPrevPrim & 0xFF000000) | (keepTag & 0xFFFFFF);
    gCharDisp.pSprt_keep = pSprt;
    return (u8 *)(((u32)pChars + 2) >> 1 << 1);
}
