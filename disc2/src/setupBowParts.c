/* identical to func_80045E78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

VOID ComposeMatrix(MATRIX*, MATRIX*, MATRIX*);
#define CompM ComposeMatrix

/**
 * Sets up the bow-gun body parts of an actor. It looks for a free bow part (six slots, starting at a
 * different index for one player id), initializes it at the hand with an identity rotation, parents it
 * to the hand part and returns 1; when every slot is taken it advances a hand timer and re-initializes
 * the selected slot instead, returning 0. The side number only shifts the part along Z.
 */
UCHAR setupBowParts(ENEMY_WORK* pEm, ULONG sideNo)
{
    PARTS_W* pO;
    PARTS_W* pParent;
    PARTS_W* pHand;
    ULONG remaining = 6;
    ULONG bowIdx;

    pO = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pO = pEm->pSin_parts_ptr + 0x11;
    }
    pHand = pEm->pSin_parts_ptr + 0xB;

    bowIdx = 0;
    do
    {
        if (PartsBow(pO)->R_0 == 0xFF)
        {
            PartsBow(pO)->R_0 = 0;
            pO->Be_flg = PARTS_BE_PRESENT;
            pO->Pos_x = 200;
            pO[1].Be_flg = PARTS_BE_PRESENT;
            pO->Pos_y = 912;
            pO->Pos_z = 0;
            if (sideNo == 1)
            {
                pO->Pos_z = 100;
            }
            if (sideNo == 2)
            {
                pO->Pos_z = -100;
            }
            *(ULONG*)&pO->M[0][0] = ONE;
            *(ULONG*)&pO->M[0][2] = 0;
            *(ULONG*)&pO->M[1][1] = ONE;
            *(ULONG*)&pO->M[2][0] = 0;
            *(ULONG*)&pO->M[2][2] = ONE;
            CompM((MATRIX*)pO->pSuper, (MATRIX*)pO->M, &pO->Workm);
            pO->Rot_y = pEm->Cdir_y;
            pParent = pEm->pSin_parts_ptr + 0xB;
            pO->Be_flg = PARTS_BE_PRESENT;
            pO->pSuper = (ULONG*)&pParent->Workm;
            pO->pOya_parts = (ULONG*)pParent;
            pHand->Timer0 = bowIdx;
            return 1;
        }
        pO += 2;
        bowIdx++;
    } while (--remaining);

    pHand->Timer0++;
    if ((SHORT)pHand->Timer0 > 2)
    {
        pHand->Timer0 = 0;
    }
    pO = pEm->pSin_parts_ptr + 0x14 + (SHORT)pHand->Timer0 * 2;
    if (pEm->Id == PLD_0E)
    {
        pO -= 3;
    }
    PartsBow(pO)->R_0 = 0;
    pO->Be_flg = PARTS_BE_PRESENT;
    pO[1].Be_flg = PARTS_BE_PRESENT;
    pO->Rot_y = pEm->Cdir_y;
    pParent = pEm->pSin_parts_ptr + 0xB;
    pO->Be_flg = PARTS_BE_PRESENT;
    pO->pSuper = (ULONG*)&pParent->Workm;
    pO->pOya_parts = (ULONG*)pParent;
    pO->Be_flg |= PARTS_BE_KEEP_WORKM;
    *(ULONG*)&pO->M[0][0] = ONE;
    *(ULONG*)&pO->M[0][2] = 0;
    *(ULONG*)&pO->M[1][1] = ONE;
    *(ULONG*)&pO->M[2][0] = 0;
    *(ULONG*)&pO->M[2][2] = ONE;
    pO->Pos_x = 200;
    pO->Pos_y = 912;
    pO->Pos_z = 0;
    if (sideNo == 1)
    {
        pO->Pos_z = 100;
    }
    if (sideNo == 2)
    {
        pO->Pos_z = -100;
    }
    CompM((MATRIX*)pO->pSuper, (MATRIX*)pO->M, &pO->Workm);
    return 0;
}
