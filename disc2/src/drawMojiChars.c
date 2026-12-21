/* identical to func_80031734 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Draws each non-space character of a text buffer as an SPRT_8 sprite at the
 * given X position, advancing 8 pixels per character.  Writes the sprite's
 * address into the ordering-table link word of each cell.  Returns the buffer
 * pointer rounded up to an even byte offset.
 */
u8 *drawMojiChars(u8 *pText, u32 x, MOJIDISP *pDisp) {
    s32 charIdx;
    u32 otColumn;
    u32 *pOtLink;
    u32 backFlag;
    u32 clutBias;
    u32 clt;
    u32 colorIdx;
    u32 keepTag;
    u32 ch;
    SPRT_8 *pSprt;
    SPRT_8 *sprtEnd;

    pSprt = gCharDisp.pSprt_8_keep;
    sprtEnd = gCharDisp.Prim_sprt_8[gDrawBufferId] + 384;

    if (pSprt == sprtEnd) {
        return pDisp->pBuff_ptr;
    }

    ch = *(u16 *)pText;
    charIdx = ch & 0x07;
    otColumn = charIdx << 1;
    backFlag = ch >> 8;
    backFlag &= 1;
    colorIdx = (ch & 0xF0) >> 3;
    clutBias = backFlag + 0x1E0;
    clt = (((((colorIdx + clutBias) << 6) | 0x10) << 16));

    pText += 2;
    pOtLink = (u32 *)&pDisp->Moji_mode[gDrawBufferId][otColumn];
    keepTag = *pOtLink;

    do {
        if (*pText != ' ') {
            *(u32 *)&pSprt->r0 = (backFlag << 25) | 0x74808080;
            *(u32 *)&pSprt->x0 = x;
            charIdx = *pText - ' ';
            *(u32 *)&pSprt->u0 = ((charIdx & 0x1F) << 3) + ((charIdx & 0xE0) << 6) + clt;
            *pOtLink = (*pOtLink & 0xFF000000) | ((u32)pSprt & 0xFFFFFF);
            pOtLink = (u32 *)pSprt;
            pSprt++;
            if (pSprt == sprtEnd) {
                break;
            }
        }
        pText++;
        x += 8;
        if (!*pText) {
            break;
        }
    } while (1);

    *pOtLink = (*pOtLink & 0xFF000000) | (keepTag & 0xFFFFFF);
    gCharDisp.pSprt_8_keep = pSprt;
    return (u8 *)(((u32)pText + 2) >> 1 << 1);
}
