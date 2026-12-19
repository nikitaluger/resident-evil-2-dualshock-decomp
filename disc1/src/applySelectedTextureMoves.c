void Texture_Move(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void Texture_Move_GT3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_8001177C[];
extern u8 D_80011798[];
extern u8 D_800117A0[];
extern u8 D_800117A4[];
extern u8 D_800117AC[];
extern u8 D_800117B8[];

typedef struct {
    u8 pad0[0x104];
    u8 f104;
    u8 f105;
    u8 pad106[8];
    u16 f10E;
    u8 pad110[0x88];
    u8 *f198;
} SArg;

/**
 * Applies predefined texture-page and CLUT moves to selected model polygon groups when entity flag
 * 0x100 is set, then clears that flag.
 */
void applySelectedTextureMoves(SArg *ent) {
    u8 gt3IdxA[0x1A];
    u8 gt4IdxA[6];
    u8 gt3IdxB[4];
    u8 gt4IdxB[5];
    u8 gt3IdxC[9];
    u8 gt4IdxC[0xE];
    u16 flags;
    u8 *model;

    memcpy(gt3IdxA, D_8001177C, 0x1A);
    memcpy(gt4IdxA, D_80011798, 6);
    memcpy(gt3IdxB, D_800117A0, 4);
    memcpy(gt4IdxB, D_800117A4, 5);
    memcpy(gt3IdxC, D_800117AC, 9);
    memcpy(gt4IdxC, D_800117B8, 0xE);
    flags = ent->f10E;
    if (flags & 0x100) {
        ent->f10E = flags & 0xFEFF;
        Texture_Move(ent->f198 + 0x610, ent->f104 + 2, 0, ent->f105 + 0x1E2);
        Texture_Move(ent->f198 + 4, ent->f104 + 2, 0, ent->f105 + 0x1E2);
        model = ent->f198 + 0x564;
        Texture_Move_GT3(model, ent->f104 + 2, 0x850000U, ent->f105 + 0x1E2, gt3IdxA);
        Texture_Move_GT4(model, ent->f104 + 2, 0x850000U, ent->f105 + 0x1E2, gt4IdxA);
        Texture_Move_GT3(model, ent->f104 + 2, 0x50U, ent->f105 + 0x1E2, gt3IdxB);
        Texture_Move_GT4(model, ent->f104 + 2, 0x50U, ent->f105 + 0x1E2, gt4IdxB);
        Texture_Move_GT3(model, ent->f104 + 2, 0x380044U, ent->f105 + 0x1E2, gt3IdxC);
        Texture_Move_GT4(model, ent->f104 + 2, 0x380044U, ent->f105 + 0x1E2, gt4IdxC);
        Texture_Move(ent->f198 + 0x814, ent->f104 + 2, 0, ent->f105 + 0x1E2);
    }
}
