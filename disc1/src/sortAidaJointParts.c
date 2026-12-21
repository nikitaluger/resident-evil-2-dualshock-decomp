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

extern u8 gCbufId[];
extern u32 gDoorWorkBase;
extern MATRIX GsWSMATRIX;
extern MATRIX gIdentityMatrix;
extern MATRIX gLightMatrix;
extern MATRIX gColorMatrix;

void Gte_light(VECTOR *v);
void SetColorMatrix(MATRIX *m);
void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2);
u32 Hit_ck_point4(VECTOR *v, u32 cut);
void sortTmdGt3(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void drawTmdMeshGt4(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);

/** Prepares the GTE matrices for one Aida joint and draws its mesh. Loads the
 * joint work matrix into the GTE light stage, combines it with the world and
 * identity matrices, culls the joint position against the hit quad, and when
 * the joint is visible sorts its GT3 polygons (sortTmdGt3) and draws its GT4
 * polygons (drawTmdMeshGt4) with the part's colour and attribute bit. */
void sortAidaJointParts(ENEMY_WORK *pEm) {
    POLY_GT4 *poly4;
    u32 hitFlag;
    PARTS_W *parts;
    MATRIX *pLightMatrix;
    u32 *packet;
    TMD_MEM *tmdHead;
    u32 polyRgb;
    u32 attribute;
    MATRIX workMatrix;
    MATRIX lightMatrix;

    parts = pEm->pSin_parts_ptr;
    Gte_light((VECTOR *)parts->Workm.t);
    SetColorMatrix(&gColorMatrix);
    CompM(&GsWSMATRIX, &gIdentityMatrix, &workMatrix);
    pLightMatrix = &lightMatrix;
    CompM(&gLightMatrix, &gIdentityMatrix, pLightMatrix);
    hitFlag = Hit_ck_point4((VECTOR *)&pEm->Pos_x, gDoorWorkBase);

    if ((hitFlag != 0) && (pEm->Be_flg & 0x80000) == 0) {
        gte_SetRotMatrix(&workMatrix);
        gte_SetTransMatrix(&workMatrix);
        gte_SetLightMatrix_c(pLightMatrix);

        parts = pEm->pSin_parts_ptr;
        polyRgb = parts->Poly_rgb;
        attribute = (parts->Attribute & 2) >> 1;
        packet = parts->pPacket2;
        tmdHead = (TMD_MEM *)parts->pTmd2;
        poly4 = (POLY_GT4 *)(packet + (u32)gCbufId[0] * 0xD);

        sortTmdGt3((TMD_MEM *)parts->pTmd,
                      (POLY_GT3 *)(parts->pPacket + (u32)gCbufId[0] * 10),
                      polyRgb, attribute);
        drawTmdMeshGt4(tmdHead, poly4, polyRgb, attribute);
    }
}
