void Texture_Move(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void Texture_Move_GT3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_80011738[];
extern u8 D_8001175C[];
extern u8 D_800118D0[];
extern u8 D_80011774[];

typedef struct {
    u8 pad0[0x104];
    u8 texPage;
    u8 clut;
    u8 pad106[8];
    u16 flags;
    u8 pad110[0x88];
    u8 *modelWork;
} ModelTexWork;

/**
 * Applies texture-move updates to a model's texture blocks, including selected GT3/GT4 polygon
 * groups with animated UV offsets and CLUT/page adjustments.
 */
void applyModelTextureMoves(ModelTexWork *work) {
    u8 gt3PolyListA[0x21];
    u8 gt4PolyListA[0xC];
    u8 gt3PolyListB[0xE];
    u8 gt4PolyListB[5];
    u8 *model;

    memcpy(gt3PolyListA, D_80011738, 0x21);
    memcpy(gt4PolyListA, D_8001175C, 0xC);
    memcpy(gt3PolyListB, D_800118D0, 0xE);
    memcpy(gt4PolyListB, D_80011774, 5);
    Texture_Move(work->modelWork + 4, work->texPage + 2, 0, work->clut + 0x1E2);
    model = work->modelWork;
    model += 0x564;
    Texture_Move_GT3(model, work->texPage + 2, 0xC0FFFA, work->clut + 0x1E2, gt3PolyListA);
    Texture_Move_GT4(model, work->texPage + 2, 0xC0FFFA, work->clut + 0x1E2, gt4PolyListA);
    Texture_Move_GT3(model, work->texPage + 2, 0x2F0000, work->clut + 0x1E2, gt3PolyListB);
    Texture_Move_GT4(model, work->texPage + 2, 0x2F0000, work->clut + 0x1E2, gt4PolyListB);
    Texture_Move(work->modelWork + 0x610, work->texPage + 2, 0, work->clut + 0x1E2);
    Texture_Move(work->modelWork + 0x6BC, work->texPage + 2, 0, work->clut + 0x1E2);
    Texture_Move(work->modelWork + 0x814, work->texPage + 2, 0, work->clut + 0x1E2);
    Texture_Move(work->modelWork + 0x8C0, work->texPage + 2, 0, work->clut + 0x1E2);
}
