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
 * Applies an enemy's shape-animation data to its parts: it first copies the base frame offsets into
 * each part's position, then for every animation block blends the frame vertices by block weight with
 * GTE scale/add operations and writes the result back to the parts.
 */
VOID applyPartsShapeAnimation(ENEMY_WORK* pEnemy, PARTS_W* pPartsW)
{
    register LONG count;
    register LONG invWeight;
    register LONG weight;
    register LONG stride;
    register PARTS_W* pSinParts;
    SVECTOR saVector;
    register SHORT* pFrame;
    register SHORT* pSrcFrame;
    ULONG headOffset;
    ULONG nextAddr;
    ULONG invBase;
    register ULONG kanCount;
    register ULONG blkCount;
    register ULONG hdrAddr;
    register ULONG frameNo;
    register ULONG* pBlockHead;
    register ULONG* pSaData;

    pBlockHead = pPartsW->pSa_dat_head;
    pSaData = pEnemy->pSa_dat;
    pSinParts = pEnemy->pSin_parts_ptr;
    pFrame = (SHORT*)(pSaData[SA_POS_OFS] + (ULONG)pSaData);
    kanCount = *(USHORT*)&pEnemy->pKan_t_ptr[1];

    headOffset = 1;
    if (pPartsW->Parts_no + 1 < kanCount)
    {
        count = (LONG)((kanCount - 1) << 15) >> 15;

        if ((ULONG)count-- > 0)
        {
            pPartsW = (PARTS_W*)(ULONG)(pFrame + 3);
            pEnemy = (ENEMY_WORK*)&pSinParts[1].Pos_z;
            do
            {
                *(LONG*)((ULONG)pEnemy - 8) = ((SHORT*)pPartsW)[0];
                *(LONG*)((ULONG)pEnemy - 4) = ((SHORT*)pPartsW)[1];
                *(LONG*)pEnemy = ((SHORT*)pPartsW)[2];

                nextAddr = (ULONG)pPartsW;
                nextAddr += 6;
                pPartsW = (PARTS_W*)nextAddr;
                nextAddr = (ULONG)pEnemy;
                nextAddr += sizeof(PARTS_W);
                pEnemy = (ENEMY_WORK*)nextAddr;
            } while ((ULONG)count-- > 0);
        }
    }

    blkCount = *(USHORT*)(pBlockHead + SA_BLK_NUM);
    stride = pSaData[SA_POS_STRIDE];
    invBase = SA_WEIGHT_FULL;
    hdrAddr = headOffset * sizeof(ULONG) + (ULONG)pBlockHead;
    do
    {
        weight = SaBlkWeight(((ULONG*)hdrAddr)[SA_BLK - 1]);
        invWeight = 0 - weight + invBase;
        frameNo = SaBlkFrame(((ULONG*)hdrAddr)[SA_BLK - 1]);
        pSrcFrame = (SHORT*)((UCHAR*)pFrame + stride * frameNo);

        count = kanCount - 1;
        if ((ULONG)count-- > 0)
        {
            pSrcFrame += 3;
            pPartsW = (PARTS_W*)&pSinParts[1].Pos_x;
            do
            {
                gte_ScaleLv12(invWeight, (LONG*)pPartsW);
                saVector.vx = pSrcFrame[0];
                saVector.vy = pSrcFrame[1];
                saVector.vz = pSrcFrame[2];
                gte_AddScaleSv12(weight, &saVector);
                gte_stlvl((LONG*)pPartsW);

                pPartsW = (PARTS_W*)((ULONG)pPartsW + sizeof(PARTS_W));
                nextAddr = (ULONG)pSrcFrame;
                nextAddr += 6;
                pSrcFrame = (SHORT*)nextAddr;
            } while ((ULONG)count-- > 0);
        }

        hdrAddr += sizeof(ULONG);
    } while (--blkCount);
}
