/* identical to func_8004B734 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct PARTS_W
{
    ULONG Be_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    UCHAR Parts_no;
    SCHAR Timer1;
    signed char Timer2;
    UCHAR Sabun_flg;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
    SHORT Sabun_cnt0;
    SHORT Timer0;
    SHORT Timer3;
    ULONG* pSa_dat_head;
    SHORT Size_x;
    SHORT Size_y;
    SHORT Size_z;
    SHORT dummy03;
    ULONG* pOya_parts;
    SHORT Free[10];
} PARTS_W;

typedef struct ENEMY_WORK
{
    UCHAR pad0[0x108];
    ULONG* pKan_t_ptr;
    UCHAR pad1[0x198 - 0x10C];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad2[0x1BC - 0x19C];
    ULONG* pSa_dat;
} ENEMY_WORK;

#define SA_POS_OFS 1
#define SA_POS_STRIDE 2
#define SA_BLK_NUM 2
#define SA_BLK 3
#define SA_WEIGHT_FULL 4095
#define SA_VTX_OFS 0
#define SA_FRM_LEN 1
#define SaBlkWeight(w) ((w) & 0xFFFF)
#define SaBlkFrame(w) ((w) >> 16)
#define SvRead(v, p)             { (v).vx = *(p)++; (v).vy = *(p)++; (v).vz = *(p)++; }
#define SvReadAt(v, p, n)        { (v).vx = (p)[(n) * 3 + 0]; (v).vy = (p)[(n) * 3 + 1]; (v).vz = (p)[(n) * 3 + 2]; }
#define PartsPosReadAt(pP, p, n) { (pP)->Pos_x = (p)[(n) * 3 + 0]; (pP)->Pos_y = (p)[(n) * 3 + 1]; (pP)->Pos_z = (p)[(n) * 3 + 2]; }
#define KanKoOfs(kan)            (*(USHORT*)(kan) & 0xFFFC)
#define KoOfs(e)                 ((e) >> 16)
#define KoNum(e)                 ((e) & 0xFFFF)
#define gte_ScaleSv12(w, v)      { gte_lddp(w); gte_ldsv(v); gte_gpf12(); }
#define gte_ScaleLv12(w, v)      { gte_lddp(w); gte_ldlvl(v); gte_gpf12(); }
#define gte_AddScaleSv12(w, v)   { gte_lddp(w); gte_ldsv(v); gte_gpl12(); }

/**
 * Applies shape-animation blend blocks to an enemy part's TMD vertices and linked child part
 * positions, weighting base and per-block SA frames into the current pose.
 */
VOID applyEnemyShapeAnimBlend(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Cnt;
    register ULONG Vtx_cnt;
    register ULONG Blk_left;
    register LONG Inv_w;
    register LONG W;
    register LONG Frm_len;
    register LONG Stride;
    register PARTS_W* pParts;
    register PARTS_W* pPw;
    SVECTOR SA_sv;
    register SVECTOR* pVtx_cur;
    register SVECTOR* pVtx;
    register ULONG* pT_head;
    register SHORT* pFrm_cur;
    register SHORT* pFrm_blk;
    register SHORT* pFrm;
    register ULONG* ko_link_ptr;
    register ULONG* pEnt_p;
    register UCHAR* pIdx;
    register ULONG Blk_cnt;
    register ULONG Blk_no;
    register ULONG h_no;

    Blk_no = 0;

    pT_head = pP_ptr->pTmd;
    Cnt = Vtx_cnt = pT_head[1];
    pVtx_cur = pVtx = (SVECTOR*)pT_head[0];

    pFrm_cur = pFrm = (SHORT*)(pP_ptr->pSa_dat_head[SA_VTX_OFS] + (ULONG)pEm->pSa_dat);

    do
    {
        SvRead(*pVtx_cur, pFrm_cur);
        pVtx_cur++;
    } while (--Cnt);

    Blk_cnt = Blk_left = pP_ptr->pSa_dat_head[SA_BLK_NUM] & 0xFFFF;

    Frm_len = pP_ptr->pSa_dat_head[SA_FRM_LEN];

    do
    {
        W = SaBlkWeight(pP_ptr->pSa_dat_head[Blk_no + SA_BLK]);
        Inv_w = SA_WEIGHT_FULL - W;

        pFrm_cur = pFrm + (Blk_no + 1) * (Frm_len >> 1);

        pVtx_cur = pVtx;

        Cnt = Vtx_cnt;

        do
        {
            gte_ScaleSv12(Inv_w, pVtx_cur);

            SvRead(SA_sv, pFrm_cur);

            gte_AddScaleSv12(W, &SA_sv);

            gte_stsv(pVtx_cur);

            Cnt--;
            pVtx_cur++;
        } while (Cnt);

        Blk_no++;
    } while (--Blk_cnt);

    pParts = pEm->pSin_parts_ptr;

    ko_link_ptr = (ULONG*)((UCHAR*)pEm->pKan_t_ptr + (KanKoOfs(pEm->pKan_t_ptr)));

    pEnt_p = ko_link_ptr + pP_ptr->Parts_no;
    pIdx = (UCHAR*)ko_link_ptr + KoOfs(*pEnt_p);

    pFrm_cur = (SHORT*)(pEm->pSa_dat[SA_POS_OFS] + (ULONG)pEm->pSa_dat);

    Cnt = KoNum(*pEnt_p);
    while (Cnt-- > 0)
    {
        pPw = pParts + *pIdx;
        PartsPosReadAt(pPw, pFrm_cur, *pIdx);
        pIdx++;
    }

    Stride = pEm->pSa_dat[SA_POS_STRIDE];

    Blk_no = 0;
    do
    {
        pIdx = (UCHAR*)ko_link_ptr + ((*pEnt_p & 0xFFFF0000) >> 16);

        h_no = (pP_ptr->pSa_dat_head[Blk_no + SA_BLK] & 0xFFFF0000) >> 16;
        pFrm_blk = (SHORT*)((UCHAR*)pFrm_cur + Stride * h_no);

        Cnt = KoNum(*pEnt_p);
        while (Cnt-- > 0)
        {
            pPw = pParts + *pIdx;
            gte_ScaleLv12(Inv_w, &pPw->Pos_x);

            SvReadAt(SA_sv, pFrm_blk, *pIdx);

            gte_AddScaleSv12(W, &SA_sv);

            gte_stlvl(&pPw->Pos_x);

            pIdx++;
        }

        Blk_no++;
    } while (--Blk_left);
}
