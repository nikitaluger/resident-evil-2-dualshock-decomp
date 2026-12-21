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

/**
 * Applies one frame of skeleton-animation (SA) data to a TMD model's vertex
 * list: first copies the frame's base vertices, then blends every weighted
 * block of vertices between that base frame and the block's own frame using
 * the GTE interpolation, with weights summing to SA_WEIGHT_FULL.
 */
VOID applySaDataToTmd(ENEMY_WORK* pEm, PARTS_W* pParts, ULONG* pTmd, ULONG* pSa_head)
{
    SVECTOR Tmp_sv;
    SVECTOR* pVtx;
    SVECTOR* pDstVtx;
    SHORT* pFrame;
    SHORT* pSaVtx;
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
    pDstVtx = pVtx = (SVECTOR*)pTmd[0];
    pSaVtx = (SHORT*)pEm->pSa_dat;
    pSaVtx = pFrame = (SHORT*)(pSa_head[SA_VTX_OFS] + (ULONG)pSaVtx);

    do
    {
        SvRead(*pDstVtx, pSaVtx);
        pDstVtx++;
        SvRead(*pDstVtx, pSaVtx);
        pDstVtx++;
        SvRead(*pDstVtx, pSaVtx);
        pDstVtx++;
        SvRead(*pDstVtx, pSaVtx);
        pDstVtx++;
        SvRead(*pDstVtx, pSaVtx);
        pDstVtx++;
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
            pSaVtx = pFrame + k * Frm_step;
            pDstVtx = pVtx;
            Vtx_left = Vtx_num;
            do
            {
                gte_lddp(W0);
                gte_ldsv(pDstVtx);
                Tmp_sv.vx = *pSaVtx++;
                gte_gpf12_b();
                Tmp_sv.vy = *pSaVtx++;
                Tmp_sv.vz = *pSaVtx;
                gte_lddp(Weight);
                gte_ldsv(&Tmp_sv);
                pSaVtx++;
                Vtx_left--;
                gte_gpl12_b();
                gte_stsv(pDstVtx);
                pDstVtx++;
            } while (Vtx_left);
            k++;
        }
        else
        {
            k++;
        }
    } while (--Blk_left);
}
