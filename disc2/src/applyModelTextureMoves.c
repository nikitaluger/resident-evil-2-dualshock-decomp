/* identical to func_8005FBB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void textureMoveAll(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void textureMoveGt3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_80011738[];
extern u8 D_8001175C[];
extern u8 D_800118D0[];
extern u8 D_80011774[];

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
 * Applies texture page and CLUT moves to a model's polygon groups, using fixed polygon-index lists for
 * selected GT3/GT4 subsets.
 */
void applyModelTextureMoves(SArg *work) {
    u8 polyListA[0x21];
    u8 polyListB[0xC];
    u8 polyListC[0xE];
    u8 polyListD[5];
    u8 *modelBase;

    memcpy(polyListA, D_80011738, 0x21);
    memcpy(polyListB, D_8001175C, 0xC);
    memcpy(polyListC, D_800118D0, 0xE);
    memcpy(polyListD, D_80011774, 5);
    textureMoveAll(work->f198 + 4, work->f104 + 2, 0, work->f105 + 0x1E2);
    modelBase = work->f198;
    modelBase += 0x564;
    textureMoveGt3(modelBase, work->f104 + 2, 0xC0FFFA, work->f105 + 0x1E2, polyListA);
    textureMoveGt4(modelBase, work->f104 + 2, 0xC0FFFA, work->f105 + 0x1E2, polyListB);
    textureMoveGt3(modelBase, work->f104 + 2, 0x2F0000, work->f105 + 0x1E2, polyListC);
    textureMoveGt4(modelBase, work->f104 + 2, 0x2F0000, work->f105 + 0x1E2, polyListD);
    textureMoveAll(work->f198 + 0x610, work->f104 + 2, 0, work->f105 + 0x1E2);
    textureMoveAll(work->f198 + 0x6BC, work->f104 + 2, 0, work->f105 + 0x1E2);
    textureMoveAll(work->f198 + 0x814, work->f104 + 2, 0, work->f105 + 0x1E2);
    textureMoveAll(work->f198 + 0x8C0, work->f104 + 2, 0, work->f105 + 0x1E2);
}
