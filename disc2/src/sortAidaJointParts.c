/* identical to sortAidaJointParts in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u32 *ver_top;
    u32 n_ver;
    u32 *nor_top;
    u32 n_nor;
    u32 *prim_top;
    u32 n_poly;
} TMD_MEM;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    u8 pad18[0x30];
    MATRIX Workm;
    u8 pad68[0x08];
    u32 Poly_rgb;
} PARTS_W;

typedef struct {
    u32 Be_flg;
    u8 pad04[0x34];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3E[0x15A];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    u32 xy0;
    u32 u0;
    u8 r1, g1, b1, cd1;
    u32 xy1;
    u32 u1;
    u8 r2, g2, b2, cd2;
    u32 xy2;
    u32 u2;
    u8 r3, g3, b3, cd3;
    u32 xy3;
    u32 u3;
} POLY_GT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    s16 x0, y0;
    u32 uv0;
    u8 r1, g1, b1, cd1;
    s16 x1, y1;
    u32 uv1;
    u8 r2, g2, b2, cd2;
    s16 x2, y2;
    u32 uv2;
} POLY_GT3;

extern u8 gDrawBufferId[];
extern u32 pVcutArea;
extern MATRIX gCameraMatrix;
extern MATRIX gIdentityMatrix;
extern MATRIX g_lightMatrix;
extern MATRIX g_colorMatrix;

void setUpLighting(VECTOR *v);
void setColorMatrix(MATRIX *m);
void ComposeMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
u32 CheckPointInVcutArea(VECTOR *v, u32 cut);
void drawTmdPolygons(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void sortTmdGt4Prims(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);

/* Sorts and draws an enemy's joint parts: sets up GTE lighting and view/light matrices, culls by V-cut visibility, then draws TMD polygons and sorts GT4 primitives. */ void sortAidaJointParts(ENEMY_WORK *pEnemy) {
    POLY_GT4 *p4;
    u32 Hit_flg;
    MATRIX *r0;
    PARTS_W *pP_ptr;
    MATRIX *m2;
    u32 *tmd2;
    TMD_MEM *pT_head;
    u32 rgb;
    u32 Att;
    MATRIX M;
    MATRIX M1;

    pP_ptr = pEnemy->pSin_parts_ptr;
    setUpLighting((VECTOR *)pP_ptr->Workm.t);
    setColorMatrix(&g_colorMatrix);
    ComposeMatrix(&gCameraMatrix, &gIdentityMatrix, &M);
    m2 = &M1;
    ComposeMatrix(&g_lightMatrix, &gIdentityMatrix, m2);
    Hit_flg = CheckPointInVcutArea((VECTOR *)&pEnemy->Pos_x, pVcutArea);

    if ((Hit_flg != 0) && (pEnemy->Be_flg & 0x80000) == 0) {
        gte_SetRotMatrix(&M);
        gte_SetTransMatrix(&M);
        gte_SetLightMatrix_c(m2);

        pP_ptr = pEnemy->pSin_parts_ptr;
        rgb = pP_ptr->Poly_rgb;
        Att = (pP_ptr->Attribute & 2) >> 1;
        tmd2 = pP_ptr->pPacket2;
        pT_head = (TMD_MEM *)pP_ptr->pTmd2;
        p4 = (POLY_GT4 *)(tmd2 + (u32)gDrawBufferId[0] * 0xD);

        drawTmdPolygons((TMD_MEM *)pP_ptr->pTmd,
                      (POLY_GT3 *)(pP_ptr->pPacket + (u32)gDrawBufferId[0] * 10),
                      rgb, Att);
        sortTmdGt4Prims(pT_head, p4, rgb, Att);
    }
}
