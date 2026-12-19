void Texture_Move(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void Texture_Move_GT3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_800117C8[];
extern u8 D_800117E8[];
extern u8 D_800117F8[];
extern u8 D_80011804[];
extern u8 D_8001180C[];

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
 * Applies a special texture-move update when the model work flag 0x100 is set.
 * Clears the flag and updates selected model packet regions by copying fixed polygon-index lists
 * and calling Texture_Move / Texture_Move_GT3 / Texture_Move_GT4 with computed tex-page/CLUT offsets.
 */
void updateModelTextureMoveSpecial(SArg *modelWork) {
    u8 gt3PolyListA[0x20];
    u8 gt4PolyListA[0xE];
    u8 gt3PolyListB[0xC];
    u8 gt4PolyListB[5];
    u8 gt4PolyListC[0xA];
    u16 flags;
    u8 *packetBase;
    u8 *__repair_phase_w;

    memcpy(gt3PolyListA, D_800117C8, 0x20);
    memcpy(gt4PolyListA, D_800117E8, 0xE);
    memcpy(gt3PolyListB, D_800117F8, 0xC);
    memcpy(gt4PolyListB, D_80011804, 5);
    memcpy(gt4PolyListC, D_8001180C, 0xA);
    flags = modelWork->f10E;
    if (flags & 0x100) {
        modelWork->f10E = flags & 0xFEFF;
        Texture_Move(modelWork->f198 + 0x814, modelWork->f104 + 2, 0, modelWork->f105 + 0x1E2);
        Texture_Move(modelWork->f198 + 0x610, modelWork->f104 + 2, 0, modelWork->f105 + 0x1E2);
        packetBase = modelWork->f198;
        packetBase += 4;
        Texture_Move_GT3(packetBase, modelWork->f104 + 2, 0, modelWork->f105 + 0x1E2, gt3PolyListA);
        Texture_Move_GT4(packetBase, modelWork->f104 + 2, 0, modelWork->f105 + 0x1E2, gt4PolyListA);
        __repair_phase_w = modelWork->f198;
        __repair_phase_w += 0x564;
        Texture_Move_GT3(__repair_phase_w, modelWork->f104 + 2, 0xAC0046U, modelWork->f105 + 0x1E2, gt3PolyListB);
        Texture_Move_GT4(__repair_phase_w, modelWork->f104 + 2, 0xAC0046U, modelWork->f105 + 0x1E2, gt4PolyListB);
        Texture_Move_GT4(__repair_phase_w, modelWork->f104 + 2, 0xFFDA0004U, modelWork->f105 + 0x1E2, gt4PolyListC);
    }
}
