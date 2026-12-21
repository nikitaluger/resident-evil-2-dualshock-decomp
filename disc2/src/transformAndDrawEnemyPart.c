typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    u8 padM[2];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad32[0x42];
    u32 *pSuper;
    u8 pad78[0x1C];
    void *pOya_parts;
} PARTS_W;

extern MATRIX gCameraMatrix;

void updateBouncingProjectilePart(PARTS_W *pP_ptr, MATRIX *wm);
void updateRotatingPartMotion(PARTS_W *pP_ptr);
void updateRyuPartMotion(PARTS_W *pP_ptr);

/**
 * "Builds a part's world matrix from its local/parent transforms, applies optional extra transforms,
 * then converts to camera space and dispatches part draw/update helpers."
 */
void transformAndDrawEnemyPart(void *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm) {
    MATRIX lm;
    MATRIX *pSuper;
    MATRIX *pM;
    VECTOR v;
    VECTOR *v1;
    MATRIX *pSrc;
    MATRIX *pDst1;
    MATRIX *pDst2;
    PARTS_W *pO;

    (void)v;

    pSuper = (MATRIX *)pP_ptr->pSuper;
    pM = (MATRIX *)pP_ptr->M;
    pO = (PARTS_W *)pP_ptr->pOya_parts;

    if ((pO->Be_flg & 0x21) == 0x20) {
        pP_ptr->Be_flg = 0x20;
        return;
    }

    if (!(be_flg & 0x40)) {
        gte_SetRotMatrix(pSuper);
        gte_SetTransMatrix(pSuper);
        gte_ldclmv(pM);
        gte_rtir();
        pSrc = (MATRIX *)&pM->m[0][1];
        pDst1 = (MATRIX *)&wm->m[0][1];
        gte_stclmv(wm);
        gte_ldclmv(pSrc);
        gte_rtir();
        pSrc = (MATRIX *)&pM->m[0][2];
        pDst2 = (MATRIX *)&wm->m[0][2];
        gte_stclmv(pDst1);
        gte_ldclmv(pSrc);
        gte_rtir();
        v1 = (VECTOR *)&pP_ptr->Pos_x;
        gte_stclmv(pDst2);
        gte_ldlv0_c(v1);
        v1 = (VECTOR *)wm->t;
        gte_stlvnl((s32 *)v1);
    }

    if (be_flg & 0x20) {
        updateBouncingProjectilePart(pP_ptr, wm);
    }

    gte_SetRotMatrix(&gCameraMatrix);
    gte_SetTransMatrix(&gCameraMatrix);
    gte_ldclmv(wm);
    gte_rtir();
    pSrc = (MATRIX *)&wm->m[0][1];
    pDst1 = (MATRIX *)&lm.m[0][1];
    gte_stclmv(&lm);
    gte_ldclmv(pSrc);
    gte_rtir();
    pSrc = (MATRIX *)&wm->m[0][2];
    pDst2 = (MATRIX *)&lm.m[0][2];
    gte_stclmv(pDst1);
    gte_ldclmv(pSrc);
    gte_rtir();
    v1 = (VECTOR *)wm->t;
    gte_stclmv(pDst2);
    gte_ldlv0_c(v1);
    v1 = (VECTOR *)lm.t;
    gte_stlvnl((s32 *)v1);

    if (be_flg & 8) {
        updateRotatingPartMotion(pP_ptr);
    } else if (be_flg & 0x10) {
        updateRyuPartMotion(pP_ptr);
    }
}
