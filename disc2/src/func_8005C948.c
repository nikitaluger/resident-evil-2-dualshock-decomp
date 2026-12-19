/* identical to func_8005C970 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void
#define SE_3D_NO_LOS 2
#define ANGLE_90 0x400
#define ANGLE_180 0x800
#define ANGLE_360 0x1000
#define SCA_PL (1 << 15)
#define SCA_EM (1 << 10)
#define SCA_LINE_3D 1

typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { USHORT left; USHORT right; } SndVolume;
typedef struct RCUT
{
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;
typedef struct ROOM_WORK_PART
{
    UCHAR pad0[0x24];
    RCUT* pRcut;
} ROOM_WORK_PART;

extern ROOM_WORK_PART* D_800CE2DC;
extern SHORT D_800D47D8;
extern UCHAR D_800A7F6C[128];
extern UCHAR D_800A7FEC[128];
extern LONG D_800E8940;
extern SHORT D_800EAE50;
extern SHORT D_800CBBE8;
extern SndVolume D_800D7550;

#define LRVT D_800A7F6C
#define PANVT D_800A7FEC
#define Sesz D_800E8940
#define Sedir D_800EAE50
#define Sedir2 D_800CBBE8
#define Pan_vol D_800D7550

int abs(int);
INT func_8008D2AC(INT);
SHORT func_8005CD7C(LONG, LONG, LONG, LONG);
ULONG func_80050830(VECTOR*, VECTOR*, ULONG, ULONG);

VOID func_8005C948(VECTOR* pVec, INT flg_3D)
{
    register LONG ck_flg0;
    register LONG ck_flg1;
    register LONG vol0;
    register LONG vol1;
    register RCUT* pView;
    VECTOR Pos;

    pView = &D_800CE2DC->pRcut[D_800D47D8];
    Pos.vx = abs(pView->View_p[0] - pVec->vx);
    Pos.vy = abs(pView->View_p[1] - pVec->vy);
    Pos.vz = abs(pView->View_p[2] - pVec->vz);

    Sesz = func_8008D2AC(Pos.vy * Pos.vy + func_8008D2AC(Pos.vx * Pos.vx + Pos.vz * Pos.vz) * func_8008D2AC(Pos.vx * Pos.vx + Pos.vz * Pos.vz)) / 250;
    if (Sesz > 0x7F)
    {
        Sesz = 127;
    }

    vol0 = func_8005CD7C(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
    vol1 = func_8005CD7C(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    vol0 -= func_8005CD7C(0, 0, pView->View_p[0], pView->View_p[2]);
    vol1 -= func_8005CD7C(0, 0, pView->View_p[0], pView->View_p[2]);
    if (vol0 < vol1)
    {
        Sedir = vol0 - (vol1 - ANGLE_360);
    }
    else
    {
        Sedir = vol0 - vol1;
    }

    if (Sedir == 0 || Sedir == ANGLE_360 || Sedir == ANGLE_180)
    {
        Pan_vol.left = Pan_vol.right = 0x7F;
    }
    else
    {
        if (Sedir & ANGLE_180)
        {
            ck_flg0 = 1;
            ck_flg1 = 0;
        }
        else
        {
            ck_flg0 = 0;
            ck_flg1 = 1;
        }
        Sedir &= (ANGLE_180 - 1);
        if (Sedir & ANGLE_90)
        {
            Sedir = ANGLE_180 - Sedir;
        }
        Sedir /= 8;
        vol0 = 127;
        vol1 = LRVT[Sedir];
        Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
        Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
    }
    Sedir2 = Sedir;

    if (Pan_vol.left > PANVT[Sesz])
    {
        Pan_vol.left -= PANVT[Sesz];
    }
    if (Pan_vol.right > PANVT[Sesz])
    {
        Pan_vol.right -= PANVT[Sesz];
    }

    Pos.vx = pVec->vx;
    Pos.vy = pVec->vy - 1500;
    Pos.vz = pVec->vz;

    if (flg_3D != SE_3D_NO_LOS && func_80050830((VECTOR*)pView->View_p, &Pos, SCA_PL | SCA_EM, SCA_LINE_3D))
    {
        Pan_vol.left = Pan_vol.left * 65 / 100;
        Pan_vol.right = Pan_vol.right * 65 / 100;
    }
    if (Pan_vol.left > 0x7F)
    {
        Pan_vol.left = 0x7F;
    }
    if (Pan_vol.right > 0x7F)
    {
        Pan_vol.right = 0x7F;
    }
}
