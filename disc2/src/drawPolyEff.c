typedef struct {
    u8 pad0[4];
    u32 ot[2][0x400];   /* 0x04: two ordering tables */
    u8 pad1[0x23B8 - 4 - 0x2000];
    u8 otIndex;        /* 0x23B8: active ordering-table buffer (gDrawBufferId) */
} GpuOtArea;

extern GpuOtArea g_pOt0;
extern PolyEff g_polyEff[1];
extern ViewMatrix gCameraMatrix;
extern s32 doorSoundPos;
extern s32 gPlayerPosY;
extern s32 gPlayerPosZ;

void RotMatrix(void *a, void *b);
void ComposeMatrix(void *a, void *b, void *c);
void GteSetRotMatrixWrapper(void *a);
void GteSetTransMatrixWrapper(void *a);

/**
 * Draws one polygon effect: builds its matrix from the effect angles and the
 * global effect position, rotates/translates it with the GTE, projects the four
 * corners of the current primitive, and links the packet into the ordering
 * table bucket chosen by the projected Z.
 */
void drawPolyEff(void) {
    PolyEff *pEff;
    PolyGt4 *pPoly;
    u32 otz;
    u32 *pOt;
    u32 *pSlot;
    u32 tag;
    ViewMatrix mat;
    ViewMatrix viewMat;

    pEff = &g_polyEff[0];
    pPoly = &pEff->prim[g_pOt0.otIndex];
    pOt = g_pOt0.ot[g_pOt0.otIndex];

    RotMatrix((void *)&pEff->cdirX, (void *)&mat);
    mat.t[0] = doorSoundPos + 1000;
    mat.t[1] = gPlayerPosY - 1000;
    mat.t[2] = gPlayerPosZ;
    ComposeMatrix((void *)&gCameraMatrix, (void *)&mat, (void *)&viewMat);
    GteSetRotMatrixWrapper((void *)&viewMat);
    GteSetTransMatrixWrapper((void *)&viewMat);

    gte_ldv3c((void *)pEff->pSv4);
    gte_rtpt();
    gte_stsxy3_gt3(pPoly);

    gte_ldv0(&pEff->pSv4[3]);
    gte_rtps();
    gte_stsxy(&pPoly->x3);

    gte_avsz4();
    gte_stotz(&otz);
    if (otz > 0x1FFF) {
        otz = 0x1FFF;
    }

    tag = pPoly->tag;
    pSlot = (u32 *)(((u32)(otz >> 3) << 2) + (u32)pOt);
    tag = (tag & 0xFF000000) | (*pSlot & 0xFFFFFF);
    pPoly->tag = tag;
    *pSlot = (*pSlot & 0xFF000000) | ((u32)pPoly & 0xFFFFFF);
}
