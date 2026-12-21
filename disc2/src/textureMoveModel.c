void textureMoveAll(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void textureMoveGt3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 gt3PolyList0[];
extern u8 gt4PolyList0[];
extern u8 gt3PolyList1[];
extern u8 gt4PolyList1[];
extern u8 gt4PolyList2[];

typedef struct {
    u8 pad0[0x104];
    u8 texPage;
    u8 clut;
    u8 pad106[8];
    u16 flagBits;
    u8 pad110[0x88];
    u8 *mw;
} TextureMoveArg;

/**
 * Relocates texture page and CLUT coordinates for a model's primitive groups.
 * When bit 0x100 of the model's flag word is set it clears that bit and shifts
 * the GT3/GT4 packet UVs of two packet regions, using stack copies of the
 * per-group primitive index lists so the originals stay intact.
 */
void textureMoveModel(TextureMoveArg *arg0) {
    u8 gt3List0[0x20];
    u8 gt4List0[0xE];
    u8 gt3List1[0xC];
    u8 gt4List1[5];
    u8 gt4List2[0xA];
    u16 flags;
    u8 *pMw;
    u8 *__repair_phase_w;

    memcpy(gt3List0, gt3PolyList0, 0x20);
    memcpy(gt4List0, gt4PolyList0, 0xE);
    memcpy(gt3List1, gt3PolyList1, 0xC);
    memcpy(gt4List1, gt4PolyList1, 5);
    memcpy(gt4List2, gt4PolyList2, 0xA);
    flags = arg0->flagBits;
    if (flags & 0x100) {
        arg0->flagBits = flags & 0xFEFF;
        textureMoveAll(arg0->mw + 0x814, arg0->texPage + 2, 0, arg0->clut + 0x1E2);
        textureMoveAll(arg0->mw + 0x610, arg0->texPage + 2, 0, arg0->clut + 0x1E2);
        pMw = arg0->mw;
        pMw += 4;
        textureMoveGt3(pMw, arg0->texPage + 2, 0, arg0->clut + 0x1E2, gt3List0);
        textureMoveGt4(pMw, arg0->texPage + 2, 0, arg0->clut + 0x1E2, gt4List0);
        __repair_phase_w = arg0->mw;
        __repair_phase_w += 0x564;
        textureMoveGt3(__repair_phase_w, arg0->texPage + 2, 0xAC0046U, arg0->clut + 0x1E2, gt3List1);
        textureMoveGt4(__repair_phase_w, arg0->texPage + 2, 0xAC0046U, arg0->clut + 0x1E2, gt4List1);
        textureMoveGt4(__repair_phase_w, arg0->texPage + 2, 0xFFDA0004U, arg0->clut + 0x1E2, gt4List2);
    }
}
