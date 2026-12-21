void textureMoveGt3(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 gt3PolyNoList0[];
extern u8 gt4PolyNoList0[];
extern u8 gt3PolyNoList1[];
extern u8 gt4PolyNoList1[];

typedef struct {
    u8 pad0[0x104];
    u8 texPage;
    u8 clutId;
    u8 pad106[8];
    u16 texAnimFlags;
    u8 pad110[0x88];
    u8 *pModelWork;
} EnemyTexAnimWork;

/**
 * Applies the current texture-animation frame to an enemy's model.
 * Copies the GT3/GT4 polygon-number lists for the frame, then, when the
 * 0x200 update bit is pending, clears it and moves the texture page, CLUT and
 * UV offsets of the affected polygons in two model work areas.
 */
void updateEnemyTextureAnimation(EnemyTexAnimWork *work) {
    u8 gt3PolyNos0[0x22];
    u8 gt4PolyNos0[0x11];
    u8 gt3PolyNos1[0x19];
    u8 gt4PolyNos1[0xA];
    u16 texAnimFlags;
    u8 *pModelWork;

    memcpy(gt3PolyNos0, gt3PolyNoList0, 0x22);
    memcpy(gt4PolyNos0, gt4PolyNoList0, 0x11);
    memcpy(gt3PolyNos1, gt3PolyNoList1, 0x19);
    memcpy(gt4PolyNos1, gt4PolyNoList1, 0xA);
    texAnimFlags = work->texAnimFlags;
    if (texAnimFlags & 0x200) {
        work->texAnimFlags = texAnimFlags & 0xFDFF;
        pModelWork = work->pModelWork;
        pModelWork += 4;
        textureMoveGt3(pModelWork, work->texPage + 2, 0x800000, work->clutId + 0x1E2, gt3PolyNos0);
        textureMoveGt4(pModelWork, work->texPage + 2, 0x800000, work->clutId + 0x1E2, gt4PolyNos0);
        pModelWork = work->pModelWork;
        pModelWork += 0x564;
        textureMoveGt3(pModelWork, work->texPage + 2, 0x34004E, work->clutId + 0x1E2, gt3PolyNos1);
        textureMoveGt4(pModelWork, work->texPage + 2, 0x34004E, work->clutId + 0x1E2, gt4PolyNos1);
    }
}
