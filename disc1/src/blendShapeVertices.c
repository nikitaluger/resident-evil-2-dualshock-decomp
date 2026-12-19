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
 * Blends weighted shape-animation frames into a TMD vertex buffer: it initialises the buffer from the
 * base frame, then for every SA block interpolates each vertex with the block weight through the GTE
 * (GPF12/GPL12) and stores the result back in place.
 */
VOID blendShapeVertices(ENEMY_WORK* pEm, PARTS_W* pP_ptr, ULONG* pTmd, ULONG* pSa_head)
{
    SVECTOR frameVtx;
    SVECTOR* pVtxBase;
    SVECTOR* pVtxDst;
    SHORT* pFrameBase;
    SHORT* pSrc;
    ULONG vtxCount;
    ULONG vtxLeft;
    ULONG blkLeft;
    ULONG frameStride;
    ULONG maxWeight;
    ULONG blk;
    ULONG weight;
    ULONG baseWeight;

    blk = 1;
    vtxLeft = vtxCount = pTmd[1];
    pVtxDst = pVtxBase = (SVECTOR*)pTmd[0];
    pSrc = (SHORT*)pEm->pSa_dat;
    pSrc = pFrameBase = (SHORT*)(pSa_head[SA_VTX_OFS] + (ULONG)pSrc);

    do
    {
        SvRead(*pVtxDst, pSrc);
        pVtxDst++;
        SvRead(*pVtxDst, pSrc);
        pVtxDst++;
        SvRead(*pVtxDst, pSrc);
        pVtxDst++;
        SvRead(*pVtxDst, pSrc);
        pVtxDst++;
        SvRead(*pVtxDst, pSrc);
        pVtxDst++;
        vtxLeft -= 5;
    } while (vtxLeft);

    maxWeight = SA_WEIGHT_FULL;
    frameStride = (UINT)pSa_head[SA_FRM_LEN] >> 1;
    blkLeft = (USHORT)pSa_head[SA_BLK_NUM];
    do
    {
        weight = (USHORT)pSa_head[blk + SA_BLK - 1];
        baseWeight = maxWeight - weight;
        if (weight)
        {
            pSrc = pFrameBase + blk * frameStride;
            pVtxDst = pVtxBase;
            vtxLeft = vtxCount;
            do
            {
                gte_lddp(baseWeight);
                gte_ldsv(pVtxDst);
                frameVtx.vx = *pSrc++;
                gte_gpf12_b();
                frameVtx.vy = *pSrc++;
                frameVtx.vz = *pSrc;
                gte_lddp(weight);
                gte_ldsv(&frameVtx);
                pSrc++;
                vtxLeft--;
                gte_gpl12_b();
                gte_stsv(pVtxDst);
                pVtxDst++;
            } while (vtxLeft);
            blk++;
        }
        else
        {
            blk++;
        }
    } while (--blkLeft);
}
