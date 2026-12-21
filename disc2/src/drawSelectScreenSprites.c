/* Select-screen sprite source record: size and texture coordinates. */
typedef struct SelectSprtDef {
    u16 w;
    u16 h;
    u8 u;
    u8 v;
} SelectSprtDef;

extern SelectSprtDef gSelectSprtDef[];

/* One select-screen sprite primitive (a Psy-Q SPRT). */
typedef struct SelectSprt {
    u8 tag[4];
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x;
    s16 y;
    u8 u;
    u8 v;
    u16 clut;
    u16 w;
    u16 h;
} SelectSprt;

extern u8 gDrawBufferId[];
extern void D_801C3A98(void);
void addPrimitive(u8 *ot, u8 *prim);

/**
 * Final select-screen draw step: for each of the six cursor sprites it copies
 * size and UVs from the per-cursor sprite definition, sets the colour, and
 * links the sprite and its draw mode into the current buffer's ordering table.
 */
void drawSelectScreenSprites(s8 *pSel) {
    s32 i;
    s32 idx;
    u8 *pCbufId;
    u8 *pOt;
    u8 *pDefEntry;
    SelectSprt *sprt;
    u8 *pPrim;
    u8 *pDrawMode;
    u8 *pDef;
    u8 bufId;
    s32 color;

    i = 0xC;
    color = 0x80;
    pCbufId = gDrawBufferId;
    pOt = gDrawBufferId - 0x23B0;
    pDef = (u8 *)((u8 *)&D_801C3A98 + 0x78) + pSel[0x784] * 6;
    for (; (u32)(i & 0xFF) < 0x12U; i++) {
        idx = i & 0xFF;
        pDefEntry = (u8 *)(idx + (s32)pDef);
        if (pDefEntry[-0xC] != 0xFF) {
            pPrim = (u8 *)(pSel + ((idx << 6) + 4));
            bufId = *pCbufId;
            sprt = (SelectSprt *)(pPrim + bufId * 0x14);
            sprt->b = color;
            sprt->g = color;
            sprt->r = color;
            sprt->w = gSelectSprtDef[pDefEntry[-0xC]].w;
            sprt->h = gSelectSprtDef[pDefEntry[-0xC]].h;
            sprt->u = gSelectSprtDef[pDefEntry[-0xC]].u;
            sprt->v = gSelectSprtDef[pDefEntry[-0xC]].v;
            pDrawMode = pPrim + (bufId * 0xC + 0x28);
            addPrimitive((u8 *)((*pCbufId << 0xC) + (s32)pOt), (u8 *)sprt);
            addPrimitive((u8 *)((*pCbufId << 0xC) + (s32)pOt), pDrawMode);
        }
    }
}
