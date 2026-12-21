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

extern u8 *gCurrentRoom;
extern OBJ_MODEL_WORK gRoomObjects[];
extern MATRIX GsWSMATRIX;
extern MATRIX gLightMatrix;
extern MATRIX gColorMatrix;

void RotMatrix(SVECTOR *v, MATRIX *m);
void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void Gte_light(VECTOR *v);
void SetColorMatrix(MATRIX *m);
void MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void SetLightMatrix(MATRIX *m);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void updateObjectGridHitState(OBJ_MODEL_WORK *pOm, u32 toumei);
u32 Hit_ck_point4(VECTOR *v, u32 cut);
void sortBombPartsGt3(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void sortBombPartsGt4(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void sortTmdGt3Flat(TMD_MEM *pT_head, u8 *pPacket, u32 rgb, u32 toumei);
void sortTmdGt4(TMD_MEM *pT_head, u8 *pPacket, u32 rgb, u32 toumei);
void sortTmdGt3(TMD_MEM *pT_head, u8 *bp, u32 rgb, u32 att);
void drawTmdMeshGt4(TMD_MEM *pT_head, u8 *bp, u32 rgb, u32 att);

/**
 * Builds transforms for active room object models, sets lighting/matrix state, and draws visible
 * object parts (including bomb-part variants) before saving previous positions.
 */
void drawRoomObjectModels(void) {
    MATRIX M;
    OBJ_MODEL_WORK *pOm;
    VECTOR *pV;
    PARTS_W *pP_ptr;
    u8 nOmodel;
    u32 Cnt;
    u32 Toumei;

    nOmodel = gCurrentRoom[2];
    Cnt = 0;
    while (Cnt < nOmodel) {
        pOm = &gRoomObjects[Cnt];
        Cnt++;

        if ((pOm->Be_flg & 1) == 0) {
            continue;
        }
        if ((pOm->Be_flg & 0x80000) != 0) {
            continue;
        }

        RotMatrix(&pOm->Cdir, (MATRIX *)pOm->M);
        CompM(pOm->pSuper, (MATRIX *)pOm->M, &pOm->Workm);
        pV = (VECTOR *)pOm->Workm.t;

        if (pOm->Id == 2) {
            pOm->Workm.t[1] -= 900;
        }

        Gte_light(pV);
        SetColorMatrix(&gColorMatrix);
        MulMatrix0(&gLightMatrix, &pOm->Workm, &M);
        SetLightMatrix(&M);
        CompM(&GsWSMATRIX, &pOm->Workm, &M);
        SetRotMatrix(&M);
        SetTransMatrix(&M);

        Toumei = (pOm->Attribute >> 1) & 1;

        if (pOm->Id == 1) {
            updateObjectGridHitState(pOm, Toumei);
        } else if ((Hit_ck_point4(pV, *(u32 *)((u8 *)gRoomObjects - 0x1FEC)) != 0) || ((pOm->Be_flg & 0x10) != 0)) {
            pP_ptr = &pOm->Parts;
            if ((pP_ptr->Be_flg & 8) != 0) {
                sortBombPartsGt3((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x28, pP_ptr);
                sortBombPartsGt4((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x34, pP_ptr);
                (*(u16 *)&pP_ptr->Free[4])++;
                if (*(u16 *)&pP_ptr->Free[4] == 30) {
                    pOm->Be_flg = 0;
                }
            } else if ((pOm->Attribute & 0x10) != 0) {
                sortTmdGt3Flat((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x28, pOm->Poly_rgb, Toumei);
                sortTmdGt4((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x34, pOm->Poly_rgb, Toumei);
            } else {
                sortTmdGt3((TMD_MEM *)pOm->pTmd, (u8 *)pOm->pPacket + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x28, pOm->Poly_rgb, Toumei);
                drawTmdMeshGt4((TMD_MEM *)pOm->pTmd2, (u8 *)pOm->pPacket2 + (u32)((u8 *)gRoomObjects)[-0x1D44] * 0x34, pOm->Poly_rgb, Toumei);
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
