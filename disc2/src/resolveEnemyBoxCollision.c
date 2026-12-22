/* identical to func_80034D0C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct AT_DATA
{
    LONG X;
    LONG Y;
    LONG Z;
    USHORT W;
    USHORT D;
    SHORT Ofs_x;
    SHORT Ofs_z;
    SHORT Ofs_y;
    USHORT At_w;
    USHORT At_d;
    USHORT At_h;
    SHORT Atw_x;
    SHORT Atw_z;
} AT_DATA;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
    UCHAR pad0[0x38 - 0x10];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    UCHAR pad1[0x84 - 0x50];
    AT_DATA Atd[4];
    UCHAR pad2[0x1E8 - 0x104];
    ULONG nOba;
    UCHAR pad3[0x214 - 0x1EC];
    ULONG Free[12];
} ENEMY_WORK;
extern LONG gEnemyBoxHitFlag;
extern LONG gEnemyBoxNOb1;
extern LONG gEnemyBoxCount2;
#define Hit_flg gEnemyBoxHitFlag
#define nOb1 gEnemyBoxNOb1
#define nOb2 gEnemyBoxCount2
#define EM_BE_DYING 2
#define EM_BE_FALLING 4
#define EM_BE_GRAPPLE_OK 0x1000
#define EM_BE_EM37_STATE 0x100000
#define DIV_S(res, num, den) ((res) = (num) / (den))
LONG isqrt(LONG);
/**
 * Tests the hit boxes (AT_DATA) of two enemy works for overlap and, when a pair intersects, pushes the
 * second enemy out along X/Z and records who was hit. Returns 1 if any box pair collided, 0 otherwise.
 */
ULONG resolveEnemyBoxCollision(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2)
{

    LONG x;         // X distance from box 1 to box 2
    LONG z;         // Z distance from box 1 to box 2
    LONG r;         // sum of both radii, then the penetration depth
    LONG r2;        // horizontal distance between the box centres, incremented before dividing
    LONG h;         // sum of both half-heights
    LONG y;         // vertical offset between the boxes
    LONG w1;        // box 1 radius
    LONG hosei_x;   // X push-out of pEm2
    LONG hosei_z;   // Z push-out of pEm2
    AT_DATA* pAtd1; // current box of pEm1
    AT_DATA* pAtd2; // current box of pEm2

    if (((pEm1->Be_flg | pEm2->Be_flg) & EM_BE_DYING) != 0)
        return 0;
    if ((pEm1->Be_flg & pEm2->Be_flg & EM_BE_GRAPPLE_OK) != 0)
        return 0;
    if ((pEm2->Be_flg & EM_BE_FALLING) != 0)
        return 0;

    nOb1 = pEm1->nOba;
    pAtd1 = pEm1->Atd;
    Hit_flg = 0;

out_loop:
    if (--nOb1 < 0)
        goto out_end;
    pAtd2 = pEm2->Atd;
    w1 = pAtd1->At_w;
    nOb2 = pEm2->nOba;
in_loop:
    if (--nOb2 < 0)
        goto in_end;
    r = w1 + pAtd2->At_w;
    x = pAtd2->X - pAtd1->X;
    if ((ULONG)(x + r) <= (ULONG)(r * 2))
    {
        z = pAtd2->Z - pAtd1->Z;
        if ((ULONG)(z + r) <= (ULONG)(r * 2))
        {
            r2 = isqrt(x * x + z * z);
            r -= r2;
            if (0 < r)
            {
                h = (ULONG)pAtd2->At_h + (ULONG)pAtd1->At_h;
                y = pAtd2->Y - pAtd1->Y;
                if ((-h < y) && (y < h))
                {
                    r2++;
                    DIV_S(hosei_x, x * r, r2);
                    y = ((LONG)pEm2->Old_y + (LONG)pAtd2->Ofs_y) - pAtd1->Y;
                    DIV_S(hosei_z, z * r, r2);

                    // not overlapping vertically last frame: on each axis where pEm2 crossed pEm1
                    // this frame, push it back toward the side it came from
                    if ((y <= -h) || (h <= y))
                    {
                        if (((pEm2->Old_x < pEm1->Pos_x) && (pEm1->Pos_x < pEm2->Pos_x)) || ((pEm1->Pos_x < pEm2->Old_x) && (pEm2->Pos_x < pEm1->Pos_x)))
                        {
                            DIV_S(hosei_x, -(x * r), r2);
                            if (hosei_x > 0)
                            {
                                hosei_x = w1 * 2 - hosei_x;
                            }
                            else
                            {
                                hosei_x = -(w1 * 2) - hosei_x;
                            }
                        }
                        if (((pEm2->Old_z < pEm1->Pos_z) && (pEm1->Pos_z < pEm2->Pos_z)) || ((pEm1->Pos_z < pEm2->Old_z) && (pEm2->Pos_z < pEm1->Pos_z)))
                        {
                            DIV_S(hosei_z, -(z * r), r2);
                            if (hosei_z > 0)
                            {
                                hosei_z = w1 * 2 - hosei_z;
                            }
                            else
                            {
                                hosei_z = -(w1 * 2) - hosei_z;
                            }
                        }
                    }

                    if ((pEm1->Be_flg & EM_BE_EM37_STATE) != 0)
                    {
                        // a positive hosei_x over 100 sets hosei_z = 100 instead of clamping
                        if (100 < ((hosei_x < 0) ? -hosei_x : hosei_x))
                        {
                            if (hosei_x < 0)
                            {
                                hosei_x = -100;
                            }
                            else
                            {
                                hosei_z = 100;
                            }
                        }
                        if (100 < ((hosei_z < 0) ? -hosei_z : hosei_z))
                        {
                            if (hosei_z < 0)
                            {
                                hosei_z = -100;
                            }
                            else
                            {
                                hosei_z = 100;
                            }
                        }
                    }

                    Hit_flg = 1;
                    pEm2->Pos_x += hosei_x;
                    pEm2->Pos_z += hosei_z;
                    pAtd2->X += hosei_x;
                    pAtd2->Z += hosei_z;
                    pEm2->At_em_no = pEm1->Work_no;
                }
            }
        }
    }
    pAtd2++;
    goto in_loop;
in_end:
    pAtd1++;
    goto out_loop;
out_end:
    return Hit_flg;
}
