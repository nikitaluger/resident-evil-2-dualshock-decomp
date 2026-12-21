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

/**
 * Builds 8x8 SPRT_8 glyph primitives for a packed moji string at a screen position, chaining them into
 * the current buffer's Moji_mode display list and advancing the keep pointer. Returns the aligned
 * pointer just past the string. This is the fixed-width variant, used when the proportional-font flag
 * is clear (buildMojiSprites handles the proportional case).
 */
u8 *buildMojiSpritesFixed(u8 *mojiStr, u32 penX, MOJIDISP *moji) {
    s32 index;
    u32 column;
    u32 *pPrevPrim;
    u32 backFlag;
    u32 clutBase;
    u32 listHeadTag;
    u32 packed;
    u32 paletteBias;
    u32 colorIndex;
    SPRT_8 *pPrim;
    SPRT_8 *pPrimLimit;

    pPrim = gMojiDispPtr.pSprt_8_keep;
    pPrimLimit = gMojiDispPtr.Prim_sprt_8[gCbufId] + 384;

    if (pPrim == pPrimLimit) {
        return moji->pBuff_ptr;
    }

    packed = *(u16 *)mojiStr;
    index = packed & 0x07;
    column = index << 1;
    backFlag = packed >> 8;
    backFlag &= 1;
    colorIndex = (packed & 0xF0) >> 3;
    paletteBias = backFlag + 0x1E0;
    clutBase = ((((colorIndex + paletteBias) << 6) | 0x10) << 16);

    mojiStr += 2;
    pPrevPrim = (u32 *)&moji->Moji_mode[gCbufId][column];
    listHeadTag = *pPrevPrim;

    do {
        if (*mojiStr != ' ') {
            *(u32 *)&pPrim->r0 = (backFlag << 25) | 0x74808080;
            *(u32 *)&pPrim->x0 = penX;
            index = *mojiStr - ' ';
            *(u32 *)&pPrim->u0 = ((index & 0x1F) << 3) + ((index & 0xE0) << 6) + clutBase;
            *pPrevPrim = (*pPrevPrim & 0xFF000000) | ((u32)pPrim & 0xFFFFFF);
            pPrevPrim = (u32 *)pPrim;
            pPrim++;
            if (pPrim == pPrimLimit) {
                break;
            }
        }
        mojiStr++;
        penX += 8;
        if (!*mojiStr) {
            break;
        }
    } while (1);

    *pPrevPrim = (*pPrevPrim & 0xFF000000) | (listHeadTag & 0xFFFFFF);
    gMojiDispPtr.pSprt_8_keep = pPrim;
    return (u8 *)(((u32)mojiStr + 2) >> 1 << 1);
}
