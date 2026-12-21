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
    s16 M[3][3];
    u8 padM[2];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Old_x2;
    s16 Old_y2;
    s16 Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 pad78[0x1C];
    u8 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Be_flg;
    u32 pad04;
    u8 Id;
    u8 pad09[3];
    u32 pad0C;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    u8 padM[2];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Old_x2;
    s16 Old_y2;
    s16 Old_z2;
    u8 pad50[4];
    MATRIX Workm;
    SVECTOR Cdir;
    u32 Poly_rgb;
    u32 *pSuper;
    s32 AtdX;
    s32 AtdY;
    s32 AtdZ;
    u8 pad90[0xBC];
    PARTS_W Parts;
} OBJ_MODEL_WORK;

extern u8 *gRoomWork;
extern OBJ_MODEL_WORK gObjectModelWork[];
extern MATRIX gCameraMatrix;
extern MATRIX g_lightMatrix;
extern MATRIX g_colorMatrix;

void RotMatrix(SVECTOR *v, MATRIX *m);
void ComposeMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void setUpLighting(VECTOR *v);
void setColorMatrix(MATRIX *m);
void mulMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void SetLightMatrix(MATRIX *m);
void GteSetRotMatrixWrapper(MATRIX *m);
void GteSetTransMatrixWrapper(MATRIX *m);
void updateEntityVcutGridFlags(OBJ_MODEL_WORK *pOm, u32 toumei);
u32 CheckPointInVcutArea(VECTOR *v, u32 cut);
void sortBombPartsGt3(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void sortBombPartsGt4(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void sortGT3(TMD_MEM *pT_head, u8 *pPacket, u32 rgb, u32 toumei);
void sortTmdPolyGt4(TMD_MEM *pT_head, u8 *pPacket, u32 rgb, u32 toumei);
void drawTmdPolygons(TMD_MEM *pT_head, u8 *bp, u32 rgb, u32 att);
void sortTmdGt4Prims(TMD_MEM *pT_head, u8 *bp, u32 rgb, u32 att);

/**
 * Draws every active room object model: builds its world and camera matrices, sets up lighting and the
 * colour matrix, submits its polygons (or the bomb-part sorter), and saves the previous position for
 * interpolation.
 */
void drawRoomObjectModels(void) {
    MATRIX M;
    OBJ_MODEL_WORK *pOm;
    VECTOR *pV;
    PARTS_W *pP_ptr;
    u8 objCount;
    u32 objIndex;
    u32 translucent;

    objCount = gRoomWork[2];
    objIndex = 0;
    while (objIndex < objCount) {
        pOm = &gObjectModelWork[objIndex];
        objIndex++;

        if ((pOm->Be_flg & 1) == 0) {
            continue;
        }
        if ((pOm->Be_flg & 0x80000) != 0) {
            continue;
        }

        RotMatrix(&pOm->Cdir, (MATRIX *)pOm->M);
        ComposeMatrix(pOm->pSuper, (MATRIX *)pOm->M, &pOm->Workm);
        pV = (VECTOR *)pOm->Workm.t;

        if (pOm->Id == 2) {
            pOm->Workm.t[1] -= 900;
        }

        setUpLighting(pV);
        setColorMatrix(&g_colorMatrix);
        mulMatrix(&g_lightMatrix, &pOm->Workm, &M);
        SetLightMatrix(&M);
        ComposeMatrix(&gCameraMatrix, &pOm->Workm, &M);
        GteSetRotMatrixWrapper(&M);
        GteSetTransMatrixWrapper(&M);

        translucent = (pOm->Attribute >> 1) & 1;

        if (pOm->Id == 1) {
            updateEntityVcutGridFlags(pOm, translucent);
        } else if ((CheckPointInVcutArea(pV, *(u32 *)((u8 *)gObjectModelWork - 0x1FEC)) != 0) || ((pOm->Be_flg & 0x10) != 0)) {
            pP_ptr = &pOm->Parts;
            if ((pP_ptr->Be_flg & 8) != 0) {
                sortBombPartsGt3((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x28, pP_ptr);
                sortBombPartsGt4((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x34, pP_ptr);
                (*(u16 *)&pP_ptr->Free[4])++;
                if (*(u16 *)&pP_ptr->Free[4] == 30) {
                    pOm->Be_flg = 0;
                }
            } else if ((pOm->Attribute & 0x10) != 0) {
                sortGT3((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x28, pOm->Poly_rgb, translucent);
                sortTmdPolyGt4((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x34, pOm->Poly_rgb, translucent);
            } else {
                drawTmdPolygons((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x28, pOm->Poly_rgb, translucent);
                sortTmdGt4Prims((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gObjectModelWork)[-0x1D44] * 0x34, pOm->Poly_rgb, translucent);
            }
        }

        pOm->Old_x = (s16)pOm->Pos_x;
        pOm->Old_y = (s16)pOm->Pos_y;
        pOm->Old_z = (s16)pOm->Pos_z;
        pOm->Old_x2 = (s16)pOm->AtdX;
        pOm->Old_y2 = (s16)pOm->AtdY;
        pOm->Old_z2 = (s16)pOm->AtdZ;
    }
}
