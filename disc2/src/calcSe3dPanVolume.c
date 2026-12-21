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

extern ROOM_WORK_PART* gRoomWork;
extern SHORT gViewIndex;
extern UCHAR g_LrvtTable[128];
extern UCHAR g_PanvtTable[128];
extern LONG g_SeDistanceAttn;
extern SHORT g_SeDirection;
extern SHORT g_SeDirection2;
extern SndVolume g_SePanVolume;

#define LRVT g_LrvtTable
#define PANVT g_PanvtTable
#define Sesz g_SeDistanceAttn
#define Sedir g_SeDirection
#define Sedir2 g_SeDirection2
#define Pan_vol g_SePanVolume

int abs(int);
INT isqrt(INT);
SHORT calcDirectionAngle(LONG, LONG, LONG, LONG);
ULONG scaCheckLine(VECTOR*, VECTOR*, ULONG, ULONG);

/**
 * Computes the stereo panning volume and direction of a 3D sound effect relative to the current room
 * view: it measures the distance for attenuation, compares the sound's bearing with the view
 * direction, folds the angle into the left/right volume tables, and scales the volume down when a wall
 * blocks the line of sight.
 */
VOID calcSe3dPanVolume(VECTOR* pSePos, INT flags3D)
{
    register LONG swapLR;
    register LONG keepLR;
    register LONG work0;
    register LONG work1;
    register RCUT* pView;
    VECTOR workVec;

    pView = &gRoomWork->pRcut[gViewIndex];
    workVec.vx = abs(pView->View_p[0] - pSePos->vx);
    workVec.vy = abs(pView->View_p[1] - pSePos->vy);
    workVec.vz = abs(pView->View_p[2] - pSePos->vz);

    Sesz = isqrt(workVec.vy * workVec.vy + isqrt(workVec.vx * workVec.vx + workVec.vz * workVec.vz) * isqrt(workVec.vx * workVec.vx + workVec.vz * workVec.vz)) / 250;
    if (Sesz > 0x7F)
    {
        Sesz = 127;
    }

    work0 = calcDirectionAngle(pView->View_p[0], pView->View_p[2], pSePos->vx, pSePos->vz);
    work1 = calcDirectionAngle(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    work0 -= calcDirectionAngle(0, 0, pView->View_p[0], pView->View_p[2]);
    work1 -= calcDirectionAngle(0, 0, pView->View_p[0], pView->View_p[2]);
    if (work0 < work1)
    {
        Sedir = work0 - (work1 - ANGLE_360);
    }
    else
    {
        Sedir = work0 - work1;
    }

    if (Sedir == 0 || Sedir == ANGLE_360 || Sedir == ANGLE_180)
    {
        Pan_vol.left = Pan_vol.right = 0x7F;
    }
    else
    {
        if (Sedir & ANGLE_180)
        {
            swapLR = 1;
            keepLR = 0;
        }
        else
        {
            swapLR = 0;
            keepLR = 1;
        }
        Sedir &= (ANGLE_180 - 1);
        if (Sedir & ANGLE_90)
        {
            Sedir = ANGLE_180 - Sedir;
        }
        Sedir /= 8;
        work0 = 127;
        work1 = LRVT[Sedir];
        Pan_vol.right = swapLR * work1 + keepLR * work0;
        Pan_vol.left = swapLR * work0 + keepLR * work1;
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

    workVec.vx = pSePos->vx;
    workVec.vy = pSePos->vy - 1500;
    workVec.vz = pSePos->vz;

    if (flags3D != SE_3D_NO_LOS && scaCheckLine((VECTOR*)pView->View_p, &workVec, SCA_PL | SCA_EM, SCA_LINE_3D))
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
