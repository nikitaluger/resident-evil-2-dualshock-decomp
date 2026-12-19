/* identical to func_8004BF90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef signed short SHORT;
typedef unsigned int ULONG;
typedef unsigned int UINT;
typedef signed int LONG;
typedef void VOID;

typedef struct {
    SHORT vx;
    SHORT vy;
    SHORT vz;
    SHORT pad;
} SVECTOR;

typedef struct ENEMY_WORK {
    UCHAR pad[0x1BC];
    USHORT* pSa_dat;
} ENEMY_WORK;

typedef struct PARTS_W {
    UCHAR pad[1];
} PARTS_W;

#define SA_VTX_OFS 0
#define SA_FRM_LEN 1
#define SA_BLK_NUM 2
#define SA_BLK 3
#define SA_WEIGHT_FULL 4095
#define SvRead(v, p) { (v).vx = *(p)++; (v).vy = *(p)++; (v).vz = *(p)++; }

VOID func_8004BF68(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head)
{
    SVECTOR Tmp_sv;
    SVECTOR* pVtx;
    SVECTOR* pVtx_w;
    SHORT* pFrm;
    SHORT* pSrc;
    ULONG Vtx_num;
    ULONG Vtx_left;
    ULONG Blk_left;
    ULONG Frm_step;
    ULONG Max_w;
    ULONG k;
    ULONG Weight;
    ULONG W0;

    k = 1;
    Vtx_left = Vtx_num = pTmd[1];
    pVtx_w = pVtx = (SVECTOR*)pTmd[0];
    pSrc = (SHORT*)pEm->pSa_dat;
    pSrc = pFrm = (SHORT*)(pSa_head[SA_VTX_OFS] + (ULONG)pSrc);

    do
    {
        SvRead(*pVtx_w, pSrc);
        pVtx_w++;
        SvRead(*pVtx_w, pSrc);
        pVtx_w++;
        SvRead(*pVtx_w, pSrc);
        pVtx_w++;
        SvRead(*pVtx_w, pSrc);
        pVtx_w++;
        SvRead(*pVtx_w, pSrc);
        pVtx_w++;
        Vtx_left -= 5;
    } while (Vtx_left);

    Max_w = SA_WEIGHT_FULL;
    Frm_step = (UINT)pSa_head[SA_FRM_LEN] >> 1;
    Blk_left = (USHORT)pSa_head[SA_BLK_NUM];
    do
    {
        Weight = (USHORT)pSa_head[k + SA_BLK - 1];
        W0 = Max_w - Weight;
        if (Weight)
        {
            pSrc = pFrm + k * Frm_step;
            pVtx_w = pVtx;
            Vtx_left = Vtx_num;
            do
            {
                gte_lddp(W0);
                gte_ldsv(pVtx_w);
                Tmp_sv.vx = *pSrc++;
                gte_gpf12_b();
                Tmp_sv.vy = *pSrc++;
                Tmp_sv.vz = *pSrc;
                gte_lddp(Weight);
                gte_ldsv(&Tmp_sv);
                pSrc++;
                Vtx_left--;
                gte_gpl12_b();
                gte_stsv(pVtx_w);
                pVtx_w++;
            } while (Vtx_left);
            k++;
        }
        else
        {
            k++;
        }
    } while (--Blk_left);
}
