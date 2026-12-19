void Texture_Move_GT3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 gTexMoveGt3List0[];
extern u8 gTexMoveGt4List0[];
extern u8 gTexMoveGt3List1[];
extern u8 gTexMoveGt4List1[];

typedef struct {
    u8 pad0[0x104];
    u8 texPage;
    u8 clut;
    u8 pad106[8];
    u16 moveFlags;
    u8 pad110[0x88];
    u8 *pPolyWork;
} SArg;

/** Applies a texture-coordinate shift to a model's GT3/GT4 polygons: when the
 *  model's texture-move flag (bit 0x100) is set, it clears the flag and moves
 *  the polygons listed in the stage tables, the first group with UV offset 0
 *  and the second with 0x34004E, using the model's texture page and CLUT. The
 *  small polygon lists are copied to the stack before the move helpers run. */
void moveModelTextures(SArg *arg0) {
    u8 gt3List0[0x13];
    u8 gt4List0[7];
    u8 gt3List1[0x19];
    u8 gt4List1[0xA];
    u16 flags;
    u8 *pPoly;

    memcpy(gt3List0, gTexMoveGt3List0, 0x13);
    memcpy(gt4List0, gTexMoveGt4List0, 7);
    memcpy(gt3List1, gTexMoveGt3List1, 0x19);
    memcpy(gt4List1, gTexMoveGt4List1, 0xA);
    flags = arg0->moveFlags;
    if (flags & 0x100) {
        arg0->moveFlags = flags & 0xFEFF;
        pPoly = arg0->pPolyWork;
        pPoly += 4;
        Texture_Move_GT3(pPoly, arg0->texPage + 2, 0, arg0->clut + 0x1E2, gt3List0);
        Texture_Move_GT4(pPoly, arg0->texPage + 2, 0, arg0->clut + 0x1E2, gt4List0);
        pPoly = arg0->pPolyWork;
        pPoly += 0x564;
        Texture_Move_GT3(pPoly, arg0->texPage + 2, 0x34004E, arg0->clut + 0x1E2, gt3List1);
        Texture_Move_GT4(pPoly, arg0->texPage + 2, 0x34004E, arg0->clut + 0x1E2, gt4List1);
    }
}
