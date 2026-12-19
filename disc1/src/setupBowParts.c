typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef unsigned int UINT;
typedef int INT;
typedef char CHAR;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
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
    CHAR Timer2;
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

typedef struct PARTS_BOW_FREE_WORK
{
    UCHAR R_0;
    UCHAR Hit_no;
    SHORT Dir_y;
    struct ENEMY_WORK* pAe;
} PARTS_BOW_FREE_WORK;

typedef struct ENEMY_WORK
{
    UCHAR pad0[8];
    UCHAR Id;
    UCHAR pad9[0x76 - 9];
    SHORT Cdir_y;
    UCHAR pad78[0x198 - 0x78];
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;

#define PartsBow(pParts) ((PARTS_BOW_FREE_WORK*)(pParts)->Free)
#define ONE 4096
#define PARTS_BE_PRESENT (1UL << 0)
#define PARTS_BE_KEEP_WORKM (1UL << 6)
#define PLD_0E 0x0E

VOID CompM(MATRIX*, MATRIX*, MATRIX*);
#define CompM CompM

/**
 * Finds and initialises one of the enemy's bow parts. It searches the six bow slots for a free one,
 * sets its scale and offset relative to the hand, links it to the hand's matrix and returns 1; when
 * every slot is busy it rotates through them, re-initialising the next slot, and returns 0.
 */
UCHAR setupBowParts(ENEMY_WORK* pEm, ULONG mode)
{
    PARTS_W* pBow;
    PARTS_W* pParent;
    PARTS_W* pHand;
    ULONG slotsLeft = 6;
    ULONG slotIdx;

    pBow = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pBow = pEm->pSin_parts_ptr + 0x11;
    }
    pHand = pEm->pSin_parts_ptr + 0xB;

    slotIdx = 0;
    do
    {
        if (PartsBow(pBow)->R_0 == 0xFF)
        {
            PartsBow(pBow)->R_0 = 0;
            pBow->Be_flg = PARTS_BE_PRESENT;
            pBow->Pos_x = 200;
            pBow[1].Be_flg = PARTS_BE_PRESENT;
            pBow->Pos_y = 912;
            pBow->Pos_z = 0;
            if (mode == 1)
            {
                pBow->Pos_z = 100;
            }
            if (mode == 2)
            {
                pBow->Pos_z = -100;
            }
            *(ULONG*)&pBow->M[0][0] = ONE;
            *(ULONG*)&pBow->M[0][2] = 0;
            *(ULONG*)&pBow->M[1][1] = ONE;
            *(ULONG*)&pBow->M[2][0] = 0;
            *(ULONG*)&pBow->M[2][2] = ONE;
            CompM((MATRIX*)pBow->pSuper, (MATRIX*)pBow->M, &pBow->Workm);
            pBow->Rot_y = pEm->Cdir_y;
            pParent = pEm->pSin_parts_ptr + 0xB;
            pBow->Be_flg = PARTS_BE_PRESENT;
            pBow->pSuper = (ULONG*)&pParent->Workm;
            pBow->pOya_parts = (ULONG*)pParent;
            pHand->Timer0 = slotIdx;
            return 1;
        }
        pBow += 2;
        slotIdx++;
    } while (--slotsLeft);

    pHand->Timer0++;
    if ((SHORT)pHand->Timer0 > 2)
    {
        pHand->Timer0 = 0;
    }
    pBow = pEm->pSin_parts_ptr + 0x14 + (SHORT)pHand->Timer0 * 2;
    if (pEm->Id == PLD_0E)
    {
        pBow -= 3;
    }
    PartsBow(pBow)->R_0 = 0;
    pBow->Be_flg = PARTS_BE_PRESENT;
    pBow[1].Be_flg = PARTS_BE_PRESENT;
    pBow->Rot_y = pEm->Cdir_y;
    pParent = pEm->pSin_parts_ptr + 0xB;
    pBow->Be_flg = PARTS_BE_PRESENT;
    pBow->pSuper = (ULONG*)&pParent->Workm;
    pBow->pOya_parts = (ULONG*)pParent;
    pBow->Be_flg |= PARTS_BE_KEEP_WORKM;
    *(ULONG*)&pBow->M[0][0] = ONE;
    *(ULONG*)&pBow->M[0][2] = 0;
    *(ULONG*)&pBow->M[1][1] = ONE;
    *(ULONG*)&pBow->M[2][0] = 0;
    *(ULONG*)&pBow->M[2][2] = ONE;
    pBow->Pos_x = 200;
    pBow->Pos_y = 912;
    pBow->Pos_z = 0;
    if (mode == 1)
    {
        pBow->Pos_z = 100;
    }
    if (mode == 2)
    {
        pBow->Pos_z = -100;
    }
    CompM((MATRIX*)pBow->pSuper, (MATRIX*)pBow->M, &pBow->Workm);
    return 0;
}
