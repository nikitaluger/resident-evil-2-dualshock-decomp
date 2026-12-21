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

extern u8 gCbufId[];
extern u32 gDoorWorkBase;
extern MATRIX GsWSMATRIX;
extern MATRIX gIdentityMatrix;
extern MATRIX gLightMatrix;
extern MATRIX gColorMatrix;

void Gte_light(VECTOR *v);
void SetColorMatrix(MATRIX *m);
void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void ScaleMatrix(MATRIX *m, VECTOR *v);
void TransposeMatrix(MATRIX *src, MATRIX *dst);
u32 Hit_ck_point4(VECTOR *v, u32 cut);
void sortTmdGt3(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void drawTmdMeshGt4(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);

/**
 * Transforms and draws one enemy joint part's TMD model.
 * Sets up lighting and world/light matrices, applies optional scale-offset transforms for flagged parts,
 * then submits the part's GT3 and GT4 packets when the part is active and visible.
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
        Gte_light((VECTOR *)(pEm->pSin_parts_ptr->Workm).t);
        SetColorMatrix(&gColorMatrix);
        CompM(&GsWSMATRIX, &gIdentityMatrix, &worldM);
        lightM = &lightWork;
        CompM(&gLightMatrix, &gIdentityMatrix, lightM);

        if ((pPart->Be_flg & 0x400) != 0) {
            scaleM = pPart->Workm;
            scale.vx = (s32)pPart->Size_x;
            scale.vy = (s32)pPart->Size_y;
            scale.vz = (s32)pPart->Size_z;
            ScaleMatrix(&scaleM, &scale);
            TransposeMatrix(&pPart->Workm, &invScaleM);
            invScaleM.t[0] = 0;
            invScaleM.t[1] = 0;
            invScaleM.t[2] = 0;
            tmpM = gIdentityMatrix;
            tmpM.t[0] = -scaleM.t[0];
            tmpM.t[1] = -scaleM.t[1];
            tmpM.t[2] = -scaleM.t[2];
            CompM(&invScaleM, &tmpM, &invScaleM);
            CompM(&scaleM, &invScaleM, &scaleM);
            CompM(&GsWSMATRIX, &scaleM, &worldM);
        }

        if ((pPart->Be_flg & 0x2000) != 0) {
            scaleM = gIdentityMatrix;
            scaleM.t[0] = pPart->Workm.t[0];
            scaleM.t[1] = pPart->Workm.t[1];
            scaleM.t[2] = pPart->Workm.t[2];
            scale.vx = (s32)pPart->Size_x;
            scale.vy = (s32)pPart->Size_y;
            scale.vz = (s32)pPart->Size_z;
            ScaleMatrix(&scaleM, &scale);
            invScaleM = gIdentityMatrix;
            invScaleM.t[0] = -scaleM.t[0];
            invScaleM.t[1] = -scaleM.t[1];
            invScaleM.t[2] = -scaleM.t[2];
            CompM(&scaleM, &invScaleM, &scaleM);
            CompM(&GsWSMATRIX, &scaleM, &worldM);
        }

        hit = Hit_ck_point4((VECTOR *)&pEm->Pos_x, gDoorWorkBase);

        if ((hit != 0) && (pEm->Be_flg & 0x80000) == 0) {
            gte_SetRotMatrix(&worldM);
            gte_SetTransMatrix(&worldM);
            gte_SetLightMatrix_c(lightM);

            rgb = pPart->Poly_rgb;
            packet2Ptr = pPart->pPacket2;
            tmd2Head = (TMD_MEM *)pPart->pTmd2;
            att = (pPart->Attribute & 2) >> 1;
            packetGt4 = (POLY_GT4 *)(packet2Ptr + (u32)gCbufId[0] * 0xD);

            sortTmdGt3((TMD_MEM *)pPart->pTmd,
                          (POLY_GT3 *)(pPart->pPacket + (u32)gCbufId[0] * 10),
                          rgb, att);
            drawTmdMeshGt4(tmd2Head, packetGt4, rgb, att);
        }
    }
}
