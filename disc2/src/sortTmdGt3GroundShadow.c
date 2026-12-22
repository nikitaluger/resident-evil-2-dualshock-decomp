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
    u8 pad00[0x60];
    s32 Workm_t1;
    u8 pad64[0x0C];
    u32 Poly_rgb;
    u8 pad74[0x24];
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad00[0x1C2];
    s16 Ground;
} ENEMY_WORK;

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
extern ENEMY_WORK *gCurrentActor;
extern MATRIX gCameraMatrix;

/**
 * Sorts a GT3 TMD part into the OT with lighting, and projects the first vertex of backfacing
 * triangles onto the ground plane to form a shadow.
 */
void sortTmdGt3GroundShadow(TMD_MEM *tmd, POLY_GT3 *packet, PARTS_W *part, u32 polyCount) {
    SVECTOR *vertexTop;
    s16 *prim;
    u32 *otBase;
    u32 *otEntry;
    SVECTOR *normal0;
    SVECTOR *vertex1;
    SVECTOR *vertex2;
    SVECTOR *vertex0;
    s32 otz;
    s32 nclip;
    u32 rgb;
    VECTOR shadowOffset;
    VECTOR *projectedTrans;
    MATRIX savedMatrix;
    MATRIX projectionMatrix;
    s32 partWorldY;
    s32 offsetY;
    s32 groundY;

    groundY = gCurrentActor->Ground;

    shadowOffset.vx = 0;
    offsetY = part->Free[0];
    shadowOffset.vy = offsetY;
    shadowOffset.vz = 0;
    gte_ReadRotMatrix_c(&savedMatrix);
    projectedTrans = (VECTOR *)projectionMatrix.t;

    partWorldY = part->Workm_t1;

    vertexTop = (SVECTOR *)tmd->ver_top;
    prim = (s16 *)tmd->prim_top;

    otBase = (u32 *)((gDrawBufferId - 0x23B4) + ((s32)gDrawBufferId[0] << 12));

    polyCount = tmd->n_poly;

    rgb = part->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;

    gte_ldrgb(&rgb);

    vertex0 = vertexTop + prim[1];
    vertex1 = vertexTop + prim[3];
    vertex2 = vertexTop + prim[5];

Loop0:
    if (polyCount == 0) {
        return;
    }

Loop1:
    gte_ldv3(vertex0, vertex1, vertex2);

    prim += 6;
    polyCount--;

    gte_rtpt_b();

    normal0 = (SVECTOR *)tmd->nor_top + prim[-6];
    vertex1 = (SVECTOR *)tmd->nor_top + prim[-4];
    vertex2 = (SVECTOR *)tmd->nor_top + prim[-2];

    gte_nclip_b();

    gte_stopz(&nclip);

    gte_avsz3();
    gte_stsxy3_gt3(packet);
    gte_stotz(&otz);

    gte_ldv3(normal0, vertex1, vertex2);
    gte_ncct();

    vertex1 = vertexTop + prim[3];
    vertex2 = vertexTop + prim[5];

    if (otz >= 0x2000) {
        otz = 0x1FFF;
    }

    otEntry = otBase + (((u32)otz >> 3) & 0x3FF);
    otz = *otEntry;
    *otEntry = (u32)packet & 0xFFFFFF;
    *(u32 *)packet = (otz & 0xFFFFFF) | 0x9000000;
    packet += 2;

    gte_strgb3_gt3(packet - 2);

    if (nclip < 0) {
        vertex0 = vertexTop + prim[1];
        goto Loop0;
    }

    shadowOffset.vy = offsetY;
    if (groundY < partWorldY + vertex0->vy + offsetY) {
        shadowOffset.vy = -partWorldY - vertex0->vy + groundY;
    }

    gte_SetRotMatrix(&gCameraMatrix);
    gte_ldlv0_c(&shadowOffset);
    gte_stlvnl((s32 *)projectedTrans);
    gte_SetTransMatrix(&projectionMatrix);
    gte_ldv0(vertex0);
    gte_rtps();
    vertex0 = vertexTop + prim[1];
    gte_stsxy(&(packet - 2)->x0);
    gte_SetRotMatrix(&savedMatrix);
    gte_SetTransMatrix(&savedMatrix);

    if (polyCount) {
        goto Loop1;
    }
}
