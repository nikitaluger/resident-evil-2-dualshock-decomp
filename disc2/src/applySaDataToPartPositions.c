/* identical to func_8004BE28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define SaBlkWeight(w) ((w) & 0xFFFF)
#define SaBlkFrame(w) ((w) >> 16)
#define gte_ScaleLv12(w, v) { gte_lddp(w); gte_ldlvl(v); gte_gpf12(); }
#define gte_AddScaleSv12(w, v) { gte_lddp(w); gte_ldsv(v); gte_gpl12(); }

/**
 * Blends SA skeleton-animation frame data into the part positions of an enemy: it copies the base
 * frame positions into the parts, then for each weighted block interpolates every part position
 * between the base frame and that block's frame using the GTE. Used when posing enemy models.
 */
VOID applySaDataToPartPositions(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register LONG count;
    register LONG invWeight;
    register LONG weight;
    register LONG frameStride;
    register PARTS_W* pParts;
    SVECTOR SA_sv;
    register SHORT* pFrm;
    register SHORT* pSrc;
    ULONG head_skip;
    ULONG next_addr;
    ULONG weightFull;
    register ULONG kanCount;
    register ULONG blockCount;
    register ULONG blockHeader;
    register ULONG frameNo;
    register ULONG* pHead;
    register ULONG* pSa_dat;

    pHead = pP_ptr->pSa_dat_head;
    pSa_dat = pEm->pSa_dat;
    pParts = pEm->pSin_parts_ptr;
    pFrm = (SHORT*)(pSa_dat[SA_POS_OFS] + (ULONG)pSa_dat);
    kanCount = *(USHORT*)&pEm->pKan_t_ptr[1];

    head_skip = 1;
    if (pP_ptr->Parts_no + 1 < kanCount)
    {
        count = (LONG)((kanCount - 1) << 15) >> 15;

        if ((ULONG)count-- > 0)
        {
            pP_ptr = (PARTS_W*)(ULONG)(pFrm + 3);
            pEm = (ENEMY_WORK*)&pParts[1].Pos_z;
            do
            {
                *(LONG*)((ULONG)pEm - 8) = ((SHORT*)pP_ptr)[0];
                *(LONG*)((ULONG)pEm - 4) = ((SHORT*)pP_ptr)[1];
                *(LONG*)pEm = ((SHORT*)pP_ptr)[2];

                next_addr = (ULONG)pP_ptr;
                next_addr += 6;
                pP_ptr = (PARTS_W*)next_addr;
                next_addr = (ULONG)pEm;
                next_addr += sizeof(PARTS_W);
                pEm = (ENEMY_WORK*)next_addr;
            } while ((ULONG)count-- > 0);
        }
    }

    blockCount = *(USHORT*)(pHead + SA_BLK_NUM);
    frameStride = pSa_dat[SA_POS_STRIDE];
    weightFull = SA_WEIGHT_FULL;
    blockHeader = head_skip * sizeof(ULONG) + (ULONG)pHead;
    do
    {
        weight = SaBlkWeight(((ULONG*)blockHeader)[SA_BLK - 1]);
        invWeight = 0 - weight + weightFull;
        frameNo = SaBlkFrame(((ULONG*)blockHeader)[SA_BLK - 1]);
        pSrc = (SHORT*)((UCHAR*)pFrm + frameStride * frameNo);

        count = kanCount - 1;
        if ((ULONG)count-- > 0)
        {
            pSrc += 3;
            pP_ptr = (PARTS_W*)&pParts[1].Pos_x;
            do
            {
                gte_ScaleLv12(invWeight, (LONG*)pP_ptr);
                SA_sv.vx = pSrc[0];
                SA_sv.vy = pSrc[1];
                SA_sv.vz = pSrc[2];
                gte_AddScaleSv12(weight, &SA_sv);
                gte_stlvl((LONG*)pP_ptr);

                pP_ptr = (PARTS_W*)((ULONG)pP_ptr + sizeof(PARTS_W));
                next_addr = (ULONG)pSrc;
                next_addr += 6;
                pSrc = (SHORT*)next_addr;
            } while ((ULONG)count-- > 0);
        }

        blockHeader += sizeof(ULONG);
    } while (--blockCount);
}
