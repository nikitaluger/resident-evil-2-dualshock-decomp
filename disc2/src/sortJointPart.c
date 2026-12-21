/* identical to sortJointPart in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u8 pad74[0x18];
    s16 Size_x;
    s16 Size_y;
    s16 Size_z;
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
void scaleMatrix(MATRIX *m, VECTOR *v);
void transposeMatrix(MATRIX *src, MATRIX *dst);
u32 CheckPointInVcutArea(VECTOR *v, u32 cut);
void drawTmdPolygons(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void sortTmdGt4Prims(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);

/**
 * Transforms and draws one enemy joint part's TMD model: it builds the world and light matrices
 * (applying scale offsets for flagged parts), loads them into the GTE, and submits the part's GT3/GT4
 * packets when the part is active and inside the current view cut.
 */
void sortJointPart(ENEMY_WORK *pEm, PARTS_W *pPart) {
    u32 hit;
    POLY_GT4 *packetGt4;
    MATRIX *lightM;
    u32 cbufNo;
    u32 *packet2Ptr;
    TMD_MEM *tmd2Head;
    u32 rgb;
    u32 att;
    MATRIX *unusedR0;
    MATRIX worldM;
    MATRIX lightWork;
    MATRIX scaleM;
    MATRIX invScaleM;
    MATRIX tmpM;
    MATRIX unusedA;
    MATRIX unusedB;
    VECTOR scale;

    (void)unusedA;
    (void)unusedB;

    if ((pPart->Be_flg & 1) != 0) {
        setUpLighting((VECTOR *)(pEm->pSin_parts_ptr->Workm).t);
        setColorMatrix(&g_colorMatrix);
        ComposeMatrix(&gCameraMatrix, &gIdentityMatrix, &worldM);
        lightM = &lightWork;
        ComposeMatrix(&g_lightMatrix, &gIdentityMatrix, lightM);

        if ((pPart->Be_flg & 0x400) != 0) {
            scaleM = pPart->Workm;
            scale.vx = (s32)pPart->Size_x;
            scale.vy = (s32)pPart->Size_y;
            scale.vz = (s32)pPart->Size_z;
            scaleMatrix(&scaleM, &scale);
            transposeMatrix(&pPart->Workm, &invScaleM);
            invScaleM.t[0] = 0;
            invScaleM.t[1] = 0;
            invScaleM.t[2] = 0;
            tmpM = gIdentityMatrix;
            tmpM.t[0] = -scaleM.t[0];
            tmpM.t[1] = -scaleM.t[1];
            tmpM.t[2] = -scaleM.t[2];
            ComposeMatrix(&invScaleM, &tmpM, &invScaleM);
            ComposeMatrix(&scaleM, &invScaleM, &scaleM);
            ComposeMatrix(&gCameraMatrix, &scaleM, &worldM);
        }

        if ((pPart->Be_flg & 0x2000) != 0) {
            scaleM = gIdentityMatrix;
            scaleM.t[0] = pPart->Workm.t[0];
            scaleM.t[1] = pPart->Workm.t[1];
            scaleM.t[2] = pPart->Workm.t[2];
            scale.vx = (s32)pPart->Size_x;
            scale.vy = (s32)pPart->Size_y;
            scale.vz = (s32)pPart->Size_z;
            scaleMatrix(&scaleM, &scale);
            invScaleM = gIdentityMatrix;
            invScaleM.t[0] = -scaleM.t[0];
            invScaleM.t[1] = -scaleM.t[1];
            invScaleM.t[2] = -scaleM.t[2];
            ComposeMatrix(&scaleM, &invScaleM, &scaleM);
            ComposeMatrix(&gCameraMatrix, &scaleM, &worldM);
        }

        hit = CheckPointInVcutArea((VECTOR *)&pEm->Pos_x, pVcutArea);

        if ((hit != 0) && (pEm->Be_flg & 0x80000) == 0) {
            gte_SetRotMatrix(&worldM);
            gte_SetTransMatrix(&worldM);
            gte_SetLightMatrix_c(lightM);

            rgb = pPart->Poly_rgb;
            packet2Ptr = pPart->pPacket2;
            tmd2Head = (TMD_MEM *)pPart->pTmd2;
            att = (pPart->Attribute & 2) >> 1;
            packetGt4 = (POLY_GT4 *)(packet2Ptr + (u32)gDrawBufferId[0] * 0xD);

            drawTmdPolygons((TMD_MEM *)pPart->pTmd,
                          (POLY_GT3 *)(pPart->pPacket + (u32)gDrawBufferId[0] * 10),
                          rgb, att);
            sortTmdGt4Prims(tmd2Head, packetGt4, rgb, att);
        }
    }
}
