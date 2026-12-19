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

extern u8 D_800CE598;
extern MOJIDISP D_800E2A68;

u8 *func_80031750(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji) {
    s32 i;
    u32 column;
    u32 *pOld_prim;
    u32 Moji_back;
    u32 Clt;
    u32 Keep_tag;
    u32 D0;
    u32 bias;
    u32 color;
    SPRT_8 *pP;
    SPRT_8 *pP_limit;

    pP = D_800E2A68.pSprt_8_keep;
    pP_limit = D_800E2A68.Prim_sprt_8[D_800CE598] + 384;

    if (pP == pP_limit) {
        return pMoji->pBuff_ptr;
    }

    D0 = *(u16 *)pBuff0;
    i = D0 & 0x07;
    column = i << 1;
    Moji_back = D0 >> 8;
    Moji_back &= 1;
    color = (D0 & 0xF0) >> 3;
    bias = Moji_back + 0x1E0;
    Clt = ((((color + bias) << 6) | 0x10) << 16);

    pBuff0 += 2;
    pOld_prim = (u32 *)&pMoji->Moji_mode[D_800CE598][column];
    Keep_tag = *pOld_prim;

    do {
        if (*pBuff0 != ' ') {
            *(u32 *)&pP->r0 = (Moji_back << 25) | 0x74808080;
            *(u32 *)&pP->x0 = Pos;
            i = *pBuff0 - ' ';
            *(u32 *)&pP->u0 = ((i & 0x1F) << 3) + ((i & 0xE0) << 6) + Clt;
            *pOld_prim = (*pOld_prim & 0xFF000000) | ((u32)pP & 0xFFFFFF);
            pOld_prim = (u32 *)pP;
            pP++;
            if (pP == pP_limit) {
                break;
            }
        }
        pBuff0++;
        Pos += 8;
        if (!*pBuff0) {
            break;
        }
    } while (1);

    *pOld_prim = (*pOld_prim & 0xFF000000) | (Keep_tag & 0xFFFFFF);
    D_800E2A68.pSprt_8_keep = pP;
    return (u8 *)(((u32)pBuff0 + 2) >> 1 << 1);
}
