/* identical to updateDoorModels in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;

typedef struct {
    SHORT m[3][3];
    SHORT pad[1];
    LONG t[3];
} MATRIX;

typedef struct {
    SHORT vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    UCHAR pad[0x28];
} POLY_GT3;

typedef struct DOOR_WORK {
    ULONG Be_flg;
    UCHAR pad4[0xC];
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    SHORT _pad36;
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT old[6];
    USHORT dummy00;
    USHORT _pad52;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    UCHAR pad84[0x144 - 0x84];
    USHORT Attribute2;
    USHORT Model_no;
    USHORT Free;
    USHORT Free2;
} DOOR_WORK;

typedef struct DOOR {
    ULONG* pPrepacket;
    ULONG* pTmd_adr;
    POLY_GT3* pPackettop;
    UCHAR pad0C[0x22C - 0x0C];
    USHORT Ctr1;
    USHORT Ctr2;
} DOOR;

typedef struct {
    UCHAR pad0[0x23F8];
    UCHAR Cbuf_id;
} GLOBAL_MIN;

typedef ULONG DOOR_PACKET_HALF[0x1400];

extern DOOR* D_800C3A38;
extern DOOR_WORK* D_800D4D90[10];
extern GLOBAL_MIN D_800CC1A0;
extern MATRIX D_8009A44C;
extern MATRIX D_8009A42C;

#define G D_800CC1A0
#define D_800C3A38 D_800C3A38
#define pDwork D_800D4D90
#define D_LIGHTMATRIX D_8009A42C
#define D_COLORMATRIX D_8009A44C

#define DOOR_ATTR2_FRAME_ANIM       0x0100
#define DOOR_ATTR2_BRIGHT_AMBIENT   0x1000


void func_8008E1AC(SVECTOR*, MATRIX*);
void func_8001468C(void*, DOOR_WORK*, void*);

/**
 * Builds GTE light and rotation matrices for each active door model, applies optional pulse animation,
 * then transforms and submits the door model for sorting/drawing.
 */
VOID func_80014234(VOID)
{
    DOOR* pDoor_tmp;
    POLY_GT3* pPacket_buf;
    register DOOR_WORK* pCdwork;
    register LONG Slot_idx;
    register MATRIX* pMtx_tmp;
    register MATRIX* pMtx_work;
    register MATRIX* pWorkm_mtx;
    MATRIX Temp_matrix;

    pDoor_tmp = D_800C3A38;
    if (G.Cbuf_id == 0)
    {
        pPacket_buf = (POLY_GT3*)pDoor_tmp->pPrepacket;
    }
    else
    {
        pPacket_buf = (POLY_GT3*)((DOOR_PACKET_HALF*)pDoor_tmp->pPrepacket)[1];
    }

    pDoor_tmp->pPackettop = pPacket_buf;
    D_800C3A38->Ctr1 = 0;

    pCdwork = pDwork[0];
    for (Slot_idx = 0; Slot_idx < 10; Slot_idx++, pCdwork++)
    {
        if (pCdwork->Be_flg)
        {
            func_8008E1AC((SVECTOR*)&pCdwork->Cdir_x, pMtx_tmp = (MATRIX*)pCdwork->M);

            if (pCdwork->Attribute2 & DOOR_ATTR2_BRIGHT_AMBIENT)
            {
                gte_SetBackColor(136, 136, 136);
            }
            else
            {
                gte_SetBackColor(68, 68, 68);
            }
            gte_SetColorMatrix_c(&D_COLORMATRIX);

            gte_SetRotMatrix(&D_LIGHTMATRIX);

            pWorkm_mtx = &pCdwork->Workm;
            gte_ldclmv(pWorkm_mtx);
            gte_rtir();
            pMtx_work = &Temp_matrix;
            gte_stclmv(pMtx_work);
            gte_ldclmv((MATRIX*)&pWorkm_mtx->m[0][1]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pMtx_work->m[0][1]);
            gte_ldclmv((MATRIX*)&pWorkm_mtx->m[0][2]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pMtx_work->m[0][2]);
            gte_SetLightMatrix_c(pMtx_work);

            if (pCdwork->Attribute2 & DOOR_ATTR2_FRAME_ANIM)
            {
                pCdwork->Free += 8;
                pCdwork->Free &= 0x1FF;
                if (pCdwork->Free & 0x100)
                {
                    pCdwork->Free2 = 0x100 - (pCdwork->Free & 0xFF);
                }
                else
                {
                    pCdwork->Free2 = pCdwork->Free & 0xFF;
                }
                pCdwork->Poly_rgb = (pCdwork->Free2 << 16) | (pCdwork->Free2 << 8) | pCdwork->Free2;
            }

            pMtx_tmp = (MATRIX*)pCdwork->pSuper;
            gte_SetRotMatrix(pMtx_tmp);
            pMtx_work = (MATRIX*)pCdwork->M;
            gte_ldclmv(pMtx_work);
            gte_rtir();
            gte_stclmv(pWorkm_mtx);
            gte_ldclmv((MATRIX*)&pMtx_work->m[0][1]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pWorkm_mtx->m[0][1]);
            gte_ldclmv((MATRIX*)&pMtx_work->m[0][2]);
            gte_rtir();
            gte_stclmv((MATRIX*)&pWorkm_mtx->m[0][2]);

            gte_SetTransMatrix(pMtx_tmp);
            gte_ldlv0_c(&pCdwork->Pos_x);
            gte_stlvl(pWorkm_mtx->t);

            gte_SetRotTransMatrix(pWorkm_mtx);

            func_8001468C((void*)&pCdwork->Attribute, pCdwork, (void*)pCdwork->pTmd);
        }
    }
}
