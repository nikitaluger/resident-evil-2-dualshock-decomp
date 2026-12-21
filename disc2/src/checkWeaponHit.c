typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void
#define ONE 4096
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;
typedef struct MODEL_WORK
{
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
} MODEL_WORK;
typedef struct ATTACK_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;
VOID ComposeMatrix(MATRIX*, MATRIX*, MATRIX*);
VOID ApplyMatrix(MATRIX*, SVECTOR*, SVECTOR*);
VOID mulMatrix(MATRIX*, MATRIX*, MATRIX*);
/**
 * Weapon hit test used by the weapon attack code: builds the oriented attack
 * box from the attack work (offset, X radius, half Z radius), transforms its
 * corners with the owner model's matrix, and checks whether the target model's
 * position lies inside it.  Returns 1 on a hit, 0 otherwise.
 */
ULONG checkWeaponHit(MODEL_WORK* pOwner, MODEL_WORK* pTarget, ATTACK_WORK* pAttackBox)
{
    SVECTOR workVec;   // scratch vector for ApplyMatrix
    SVECTOR edgeX;     // edge along R_x, rotated
    SVECTOR edgeZ;     // edge along Half_R_z * 2, rotated
    SVECTOR corner0;   // base corner (quarter scale), then the target minus it
    SVECTOR corner1;   // corner at the end of the R_x edge, then the target minus it
    SVECTOR corner2;   // corner at the end of the Z edge, then the target minus it
    MATRIX matA;       // box offset, then the edge matrix of the sign test
    MATRIX matB;       // box offset in the world, then the target-minus-corner matrix

    *(LONG*)&matA.m[0][0] = ONE;
    *(LONG*)&matA.m[0][2] = 0;
    *(LONG*)&matA.m[1][1] = ONE;
    *(LONG*)&matA.m[2][0] = 0;
    *(LONG*)&matA.m[2][2] = ONE;
    matA.t[0] = pAttackBox->Off_x;
    matA.t[1] = 0;
    matA.t[2] = -pAttackBox->Off_z - pAttackBox->Half_R_z * 4;
    ComposeMatrix((MATRIX*)pOwner->M, &matA, &matB);
    corner0.vx = matB.t[0] >> 2;
    corner0.vy = 0;
    corner0.vz = matB.t[2] >> 2;

    *(LONG*)&workVec.vx = pAttackBox->R_x;
    *(LONG*)&workVec.vz = 0;
    ApplyMatrix((MATRIX*)pOwner->M, &workVec, &edgeX);

    *(LONG*)&workVec.vx = 0;
    *(LONG*)&workVec.vz = pAttackBox->Half_R_z * 2;
    ApplyMatrix((MATRIX*)pOwner->M, &workVec, &edgeZ);

    *(LONG*)&corner1.vx = corner0.vx + edgeX.vx;
    corner1.vz = corner0.vz + edgeX.vz;

    *(LONG*)&corner2.vx = corner0.vx + edgeZ.vx;
    corner2.vz = corner0.vz + edgeZ.vz;

    *(LONG*)&corner0.vx = (pTarget->Pos_x >> 2) - corner0.vx;
    corner0.vz = (pTarget->Pos_z >> 2) - corner0.vz;
    *(LONG*)&corner1.vx = (pTarget->Pos_x >> 2) - corner1.vx;
    corner1.vz = (pTarget->Pos_z >> 2) - corner1.vz;
    *(LONG*)&corner2.vx = (pTarget->Pos_x >> 2) - corner2.vx;
    corner2.vz = (pTarget->Pos_z >> 2) - corner2.vz;

    *(LONG*)&matA.m[0][0] = edgeX.vx;
    matA.m[0][2] = edgeX.vz;
    matA.m[1][0] = edgeZ.vx;
    *(LONG*)&matA.m[1][1] = edgeZ.vz << 16;

    matB.m[0][0] = corner0.vx;
    matB.m[0][1] = corner1.vx;
    *(LONG*)&matB.m[0][2] = corner2.vx;
    *(LONG*)&matB.m[1][1] = 0;
    matB.m[2][0] = corner0.vz;
    matB.m[2][1] = corner1.vz;
    matB.m[2][2] = corner2.vz;
    mulMatrix(&matA, &matB, &matA);

    if ((matA.m[0][0] & 0x8000) != (matA.m[0][1] & 0x8000) && (matA.m[1][0] & 0x8000) != (matA.m[1][2] & 0x8000))
    {
        return 1;
    }
    return 0;
}
