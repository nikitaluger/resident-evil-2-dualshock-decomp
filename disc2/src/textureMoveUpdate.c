void textureMoveAll(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void textureMoveGt3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_8001177C[];
extern u8 D_80011798[];
extern u8 D_800117A0[];
extern u8 D_800117A4[];
extern u8 D_800117AC[];
extern u8 D_800117B8[];

/* Model work area touched by the texture-move routines. */
typedef struct {
    u8 pad0[0x104];
    u8 texPage;        /* 0x104: base texture page */
    u8 clut;           /* 0x105: base CLUT id */
    u8 pad106[8];
    u16 flags;         /* 0x10E: bit 0x100 = texture setup changed */
    u8 pad110[0x88];
    u8 *pData;         /* 0x198: model data base */
} TextureMoveWork;

/**
 * Re-applies a model's texture page and CLUT after its "texture changed" flag (0x100) is set:
 * clears the flag and moves the tpage/clut of the whole model and of its 3- and 4-vertex
 * polygon groups at 0x564, using the constant polygon-number lists to pick the primitives.
 */
void textureMoveUpdate(TextureMoveWork *work) {
    u8 polyList1[0x1A];
    u8 polyList2[6];
    u8 polyList3[4];
    u8 polyList4[5];
    u8 polyList5[9];
    u8 polyList6[0xE];
    u16 flags;
    u8 *pPoly;

    memcpy(polyList1, D_8001177C, 0x1A);
    memcpy(polyList2, D_80011798, 6);
    memcpy(polyList3, D_800117A0, 4);
    memcpy(polyList4, D_800117A4, 5);
    memcpy(polyList5, D_800117AC, 9);
    memcpy(polyList6, D_800117B8, 0xE);
    flags = work->flags;
    if (flags & 0x100) {
        work->flags = flags & 0xFEFF;
        textureMoveAll(work->pData + 0x610, work->texPage + 2, 0, work->clut + 0x1E2);
        textureMoveAll(work->pData + 4, work->texPage + 2, 0, work->clut + 0x1E2);
        pPoly = work->pData + 0x564;
        textureMoveGt3(pPoly, work->texPage + 2, 0x850000U, work->clut + 0x1E2, polyList1);
        textureMoveGt4(pPoly, work->texPage + 2, 0x850000U, work->clut + 0x1E2, polyList2);
        textureMoveGt3(pPoly, work->texPage + 2, 0x50U, work->clut + 0x1E2, polyList3);
        textureMoveGt4(pPoly, work->texPage + 2, 0x50U, work->clut + 0x1E2, polyList4);
        textureMoveGt3(pPoly, work->texPage + 2, 0x380044U, work->clut + 0x1E2, polyList5);
        textureMoveGt4(pPoly, work->texPage + 2, 0x380044U, work->clut + 0x1E2, polyList6);
        textureMoveAll(work->pData + 0x814, work->texPage + 2, 0, work->clut + 0x1E2);
    }
}
