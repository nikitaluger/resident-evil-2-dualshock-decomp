/* identical to func_800318A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern s8 D_8009DDF0[];
extern s8 D_8009DDF1[];

u8 *func_800318C0(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji) {
    s32 i;
    s32 D0;
    s32 Size;
    u32 *pOld_prim;
    s32 glyph_offset;
    s32 prop_index;
    u32 sprite_code;
    u32 Moji_back;
    u32 Clt;
    u32 Keep_tag;
    u32 Prop;
    u32 D1;
    SPRT *pP;
    SPRT *pP_limit;

    pP = D_800E2A68.pSprt_keep;
    pP_limit = D_800E2A68.Prim_sprt[D_800CE598] + 256;

    if (pP == pP_limit) {
        return pMoji->pBuff_ptr;
    }

    D1 = *(u16 *)pBuff0;
    i = D1 & 0x07;
    D0 = i << 1;
    Moji_back = (D1 >> 8) & 1;
    Prop = D1 & 0x4000;
    Clt = (((((D1 & 0xF0) >> 3) + (u16)(Moji_back + 0x1E0)) << 6) | 0x10) << 16;

    pBuff0 += 2;
    pOld_prim = (u32 *)&pMoji->Moji_mode[D_800CE598][D0];
    Keep_tag = *pOld_prim;
    Moji_back <<= 25;
    sprite_code = Moji_back | 0x64808080;

    do {
        Size = 14;
        if (*pBuff0 != ' ') {
            if (Prop) {
                glyph_offset = *pBuff0 - 36;
                if ((u32)glyph_offset < 87) {
                    prop_index = glyph_offset << 1;
                    prop_index |= prop_index & 3;
                    Pos -= (s8)D_8009DDF0[prop_index];
                    Size = (s8)D_8009DDF1[prop_index] + (s8)D_8009DDF0[prop_index];
                }
            }
            *(u32 *)&pP->col = sprite_code;
            *(u32 *)&pP->x0 = Pos;
            *(u32 *)&pP->u0 = (((*pBuff0 % 18) * 14) + ((((*pBuff0 / 18) * 14) << 8))) + Clt;
            *(u32 *)&pP->w = 0x000E000E;
            *pOld_prim = (*pOld_prim & 0xFF000000) | ((u32)pP & 0xFFFFFF);
            pOld_prim = (u32 *)pP;
            pP++;
            if (pP == pP_limit) {
                break;
            }
            pBuff0++;
        } else {
            if (Prop) {
                Pos -= (s8)D_8009DDF0[0];
                Size = (s8)D_8009DDF0[1] + (s8)D_8009DDF0[0];
            }
            pBuff0++;
        }
        Pos += Size;
    } while (*pBuff0);

    *pOld_prim = (*pOld_prim & 0xFF000000) | (Keep_tag & 0xFFFFFF);
    D_800E2A68.pSprt_keep = pP;
    return (u8 *)(((u32)pBuff0 + 2) >> 1 << 1);
}
