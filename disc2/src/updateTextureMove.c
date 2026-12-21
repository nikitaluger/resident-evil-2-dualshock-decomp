void textureMoveGt3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_800118E0[];
extern u8 D_800118F4[];
extern u8 gt3PolyNoList1[];
extern u8 gt4PolyNoList1[];

/* Partial view of the enemy model work this routine drives. */
typedef struct TexMoveWork {
    u8 pad0[0x104];
    u8 texPage;     /* 0x104: texture page base */
    u8 clut;        /* 0x105: CLUT base */
    u8 pad106[8];
    u16 flags;      /* 0x10E: bit 0x100 = texture move pending */
    u8 pad110[0x88];
    u8 *pData;      /* 0x198: model polygon data */
} TexMoveWork;

/**
 * Applies a pending texture move to an enemy model. When the 0x100 flag is set
 * it clears it and runs the GT3/GT4 texture-move helpers over two blocks of the
 * model's polygon data (the second block with an explicit texture-page value),
 * using the model's texture page and CLUT base and precomputed polygon lists.
 */
void updateTextureMove(TexMoveWork *pWork) {
    u8 polyListGt3A[0x13];
    u8 polyListGt4A[7];
    u8 polyListGt3B[0x19];
    u8 polyListGt4B[0xA];
    u16 flags;
    u8 *w;

    memcpy(polyListGt3A, D_800118E0, 0x13);
    memcpy(polyListGt4A, D_800118F4, 7);
    memcpy(polyListGt3B, gt3PolyNoList1, 0x19);
    memcpy(polyListGt4B, gt4PolyNoList1, 0xA);
    flags = pWork->flags;
    if (flags & 0x100) {
        pWork->flags = flags & 0xFEFF;
        w = pWork->pData;
        w += 4;
        textureMoveGt3(w, pWork->texPage + 2, 0, pWork->clut + 0x1E2, polyListGt3A);
        textureMoveGt4(w, pWork->texPage + 2, 0, pWork->clut + 0x1E2, polyListGt4A);
        w = pWork->pData;
        w += 0x564;
        textureMoveGt3(w, pWork->texPage + 2, 0x34004E, pWork->clut + 0x1E2, polyListGt3B);
        textureMoveGt4(w, pWork->texPage + 2, 0x34004E, pWork->clut + 0x1E2, polyListGt4B);
    }
}
