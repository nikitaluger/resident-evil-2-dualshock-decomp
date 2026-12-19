void Texture_Move_GT3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_80011924[];
extern u8 D_80011948[];
extern u8 gTexMoveGt3List1[];
extern u8 gTexMoveGt4List1[];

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
 * Applies the enemy model's texture animation when the texture-move flag is set. Clears the flag and
 * updates selected GT3/GT4 polygon UV regions using the model's texture page and CLUT settings.
 */
void updateEnemyTextureAnimation(SArg *arg0) {
    u8 gt3PolyListA[0x22];
    u8 gt4PolyListA[0x11];
    u8 gt3PolyListB[0x19];
    u8 gt4PolyListB[0xA];
    u16 flags;
    u8 *modelWork;

    memcpy(gt3PolyListA, D_80011924, 0x22);
    memcpy(gt4PolyListA, D_80011948, 0x11);
    memcpy(gt3PolyListB, gTexMoveGt3List1, 0x19);
    memcpy(gt4PolyListB, gTexMoveGt4List1, 0xA);
    flags = arg0->f10E;
    if (flags & 0x200) {
        arg0->f10E = flags & 0xFDFF;
        modelWork = arg0->f198;
        modelWork += 4;
        Texture_Move_GT3(modelWork, arg0->f104 + 2, 0x800000, arg0->f105 + 0x1E2, gt3PolyListA);
        Texture_Move_GT4(modelWork, arg0->f104 + 2, 0x800000, arg0->f105 + 0x1E2, gt4PolyListA);
        modelWork = arg0->f198;
        modelWork += 0x564;
        Texture_Move_GT3(modelWork, arg0->f104 + 2, 0x34004E, arg0->f105 + 0x1E2, gt3PolyListB);
        Texture_Move_GT4(modelWork, arg0->f104 + 2, 0x34004E, arg0->f105 + 0x1E2, gt4PolyListB);
    }
}
