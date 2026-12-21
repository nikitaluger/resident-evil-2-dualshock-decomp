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

extern ROOM_WORK_PART* gCurrentRoom;          /* G.gCurrentRoom */
extern SHORT gCutNo;                  /* G.SaveData.gCutNo: active camera cut */
extern UCHAR gSePanTbl[128];           /* direction/8 -> pan level */
extern UCHAR gSeDistTbl[128];          /* distance -> attenuation */
extern LONG gSeDist;                  /* clamped 3D distance */
extern SHORT gSeDir;                  /* source direction angle */
extern SHORT gSeDirBak;               /* saved direction angle */
extern SndVolume gSePanVol;           /* resulting left/right volume */

int abs(int);
INT SquareRoot0(INT);
SHORT Snd_se_dir_ck(LONG, LONG, LONG, LONG);
ULONG scaCheckLine(VECTOR*, VECTOR*, ULONG, ULONG);

/**
 * Positions a sound effect in 3D relative to the active camera cut.
 * Computes the distance from the camera to the source (clamped to 0..127),
 * folds the source direction into a pan angle, and derives the left/right
 * volumes from the pan and distance curves. A blocked line of sight between
 * the camera and the source lowers both volumes; the result is left in
 * gSePanVol for the sound driver.
 */
VOID Snd_se_3D(VECTOR* pSrcPos, INT flg3d)
{
    register LONG flip;      /* source in the back half: swap left/right */
    register LONG noFlip;
    register LONG val0;
    register LONG val1;
    register RCUT* pCut;
    VECTOR workPos;

    pCut = &gCurrentRoom->pRcut[gCutNo];
    workPos.vx = abs(pCut->View_p[0] - pSrcPos->vx);
    workPos.vy = abs(pCut->View_p[1] - pSrcPos->vy);
    workPos.vz = abs(pCut->View_p[2] - pSrcPos->vz);

    gSeDist = SquareRoot0(workPos.vy * workPos.vy + SquareRoot0(workPos.vx * workPos.vx + workPos.vz * workPos.vz) * SquareRoot0(workPos.vx * workPos.vx + workPos.vz * workPos.vz)) / 250;
    if (gSeDist > 0x7F)
    {
        gSeDist = 127;
    }

    val0 = Snd_se_dir_ck(pCut->View_p[0], pCut->View_p[2], pSrcPos->vx, pSrcPos->vz);
    val1 = Snd_se_dir_ck(pCut->View_p[0], pCut->View_p[2], pCut->View_r[0], pCut->View_r[2]);
    val0 -= Snd_se_dir_ck(0, 0, pCut->View_p[0], pCut->View_p[2]);
    val1 -= Snd_se_dir_ck(0, 0, pCut->View_p[0], pCut->View_p[2]);
    if (val0 < val1)
    {
        gSeDir = val0 - (val1 - ANGLE_360);
    }
    else
    {
        gSeDir = val0 - val1;
    }

    if (gSeDir == 0 || gSeDir == ANGLE_360 || gSeDir == ANGLE_180)
    {
        gSePanVol.left = gSePanVol.right = 0x7F;
    }
    else
    {
        if (gSeDir & ANGLE_180)
        {
            flip = 1;
            noFlip = 0;
        }
        else
        {
            flip = 0;
            noFlip = 1;
        }
        gSeDir &= (ANGLE_180 - 1);
        if (gSeDir & ANGLE_90)
        {
            gSeDir = ANGLE_180 - gSeDir;
        }
        gSeDir /= 8;
        val0 = 127;
        val1 = gSePanTbl[gSeDir];
        gSePanVol.right = flip * val1 + noFlip * val0;
        gSePanVol.left = flip * val0 + noFlip * val1;
    }
    gSeDirBak = gSeDir;

    if (gSePanVol.left > gSeDistTbl[gSeDist])
    {
        gSePanVol.left -= gSeDistTbl[gSeDist];
    }
    if (gSePanVol.right > gSeDistTbl[gSeDist])
    {
        gSePanVol.right -= gSeDistTbl[gSeDist];
    }

    workPos.vx = pSrcPos->vx;
    workPos.vy = pSrcPos->vy - 1500;
    workPos.vz = pSrcPos->vz;

    if (flg3d != SE_3D_NO_LOS && scaCheckLine((VECTOR*)pCut->View_p, &workPos, SCA_PL | SCA_EM, SCA_LINE_3D))
    {
        gSePanVol.left = gSePanVol.left * 65 / 100;
        gSePanVol.right = gSePanVol.right * 65 / 100;
    }
    if (gSePanVol.left > 0x7F)
    {
        gSePanVol.left = 0x7F;
    }
    if (gSePanVol.right > 0x7F)
    {
        gSePanVol.right = 0x7F;
    }
}
