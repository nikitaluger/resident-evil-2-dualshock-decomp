/* identical to func_80040350 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define ONE 4096
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct RCUT
{
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;
typedef struct ROOM_WORK
{
    UCHAR pad[0x24];
    RCUT* pRcut;
} ROOM_WORK;
typedef struct ENEMY_WORK
{
    UCHAR pad[0x10E];
    USHORT Type;
} ENEMY_WORK;
typedef struct PARTS_W
{
    UCHAR pad[0x48];
    MATRIX Workm;
} PARTS_W;
typedef struct PL_VIEW_OFS
{
    SHORT Ofs_dist;
    SHORT Dir_vx;
    SHORT Dir_vy;
    SHORT Ofs_height;
} PL_VIEW_OFS;
typedef struct SAVE_DATA
{
    UCHAR pad[0x238];
    SHORT Cut_no;
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* pRoom;
    UCHAR pad1[0x3A0B - 0x2140];
    UCHAR Enemy_num;
    UCHAR pad2[0x8400 - 0x3A0C];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern UCHAR g_gunFlashViewNo[20];
extern PL_VIEW_OFS g_gunFlashViewOfs[3];
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
#define PlWeapon(pPl) ((pPl)->Type & 0xFFF)
#define ANGLE_90 1024
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall((((id) << 24) | (((((clut) << 3) + (move))) << 16) | (mag)), (dir_y), (pmat), (svec))
LONG getDirectionAngle(LONG x0, LONG z0, LONG x1, LONG z1);
INT randByte(VOID);
UCHAR espCall(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);
VOID normalizeVector(VECTOR* p0, VECTOR* p1);
VOID ApplyMatrixSV(MATRIX* p0, SVECTOR* p1, VECTOR* p2);
VOID ApplyMatrix(MATRIX* p0, SVECTOR* p1, SVECTOR* p2);
VOID OuterProduct0(VECTOR* p0, VECTOR* p1, VECTOR* p2);
VOID RotMatrixY(LONG ang, MATRIX* p0);
/**
 * Spawns the muzzle-flash effect for the player's current weapon. It looks up the camera view tied to
 * the weapon, tests whether the current room camera cut is looking toward the player's parts, and then
 * emits jittered effect sprites just ahead of the camera.
 */
VOID spawnGunFlashEffect(ENEMY_WORK* pEm, PARTS_W* pParts)
{
    RCUT*     pCut;              // current room camera cut
    LONG      view_no;           // g_gunFlashViewNo value (1-based, 0 = none)
    LONG      idx;               // g_gunFlashViewOfs row
    SHORT     Dir;               // camera yaw
    SHORT     Ofs_dist;          // Ofs_dist of the row
    SHORT     Ofs_height;        // Ofs_height of the row
    INT       Dvx;               // camera look vector, X
    INT       Dvz;               // camera look vector, Z
    SVECTOR   Dist;              // side offset before rotation, then the point 512 ahead of the camera
    MATRIX    Rot;               // rotation matrix about Y
    SVECTOR   Svec;              // rotated offset, then the table's direction, then each effect position
    VECTOR    Dir_vec;           // camera look direction
    VECTOR    Left;              // vector from pParts to one test point, then its cross product with Norm
    VECTOR    Right;             // the same for the other test point
    VECTOR    Norm;              // the table's direction rotated by pParts->Workm
    ULONG     Sign;              // sign bit mask
    volatile UCHAR Reserved[8];  // stack padding, never accessed

    if (G.Enemy_num >= 3)
    {
        return;
    }
    view_no = g_gunFlashViewNo[PlWeapon(pEm)];
    if (view_no == 0)
    {
        return;
    }
    idx = view_no - 1;
    Ofs_dist = g_gunFlashViewOfs[idx].Ofs_dist;
    Ofs_height = g_gunFlashViewOfs[idx].Ofs_height;
    pCut = &G.pRoom->pRcut[G.SaveData.Cut_no];
    Dvx = pCut->View_r[0] - pCut->View_p[0];
    Dvz = pCut->View_r[2] - pCut->View_p[2];
    Dir = getDirectionAngle(pCut->View_p[0], pCut->View_p[2], pCut->View_r[0], pCut->View_r[2]);

    Dist.vx = Ofs_dist;
    Dist.vy = 0;
    Dist.vz = 0;
    // identity matrix by word stores; the last also clears the pad after m[2][2]
    *(LONG*)&Rot.m[0][0] = ONE;
    *(LONG*)&Rot.m[0][2] = 0;
    *(LONG*)&Rot.m[1][1] = ONE;
    *(LONG*)&Rot.m[2][0] = 0;
    *(LONG*)&Rot.m[2][2] = ONE;
    RotMatrixY(Dir + ANGLE_90, &Rot);
    ApplyMatrix(&Rot, &Dist, &Svec);

    Left.vx = (pCut->View_p[0] + Svec.vx - pParts->Workm.t[0]) >> 4;
    Left.vy = ((pCut->View_p[1] + Ofs_dist) - pParts->Workm.t[1] - Ofs_height) >> 4;
    Left.vz = (pCut->View_p[2] + Svec.vz - pParts->Workm.t[2]) >> 4;
    Right.vx = (pCut->View_p[0] - Svec.vx - pParts->Workm.t[0]) >> 4;
    Right.vy = ((pCut->View_p[1] - Ofs_dist) - pParts->Workm.t[1] - Ofs_height) >> 4;
    Right.vz = (pCut->View_p[2] - Svec.vz - pParts->Workm.t[2]) >> 4;

    Svec.vx = g_gunFlashViewOfs[idx].Dir_vx;
    Svec.vy = g_gunFlashViewOfs[idx].Dir_vy;
    Svec.vz = 0;
    ApplyMatrixSV(&pParts->Workm, &Svec, &Norm);
    OuterProduct0(&Norm, &Left, &Left);
    OuterProduct0(&Norm, &Right, &Right);

    Sign = 0x80000000;
    if ((Left.vy < 0) && !(Right.vy & Sign) && ((Left.vx ^ Right.vx) & Sign) && ((Left.vz ^ Right.vz) & Sign))
    {
        Dir_vec.vx = Dvx;
        Dir_vec.vy = pCut->View_r[1] - pCut->View_p[1];
        Dir_vec.vz = Dvz;
        normalizeVector(&Dir_vec, &Dir_vec);

        Svec.vx = ((SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0]) - ((ULONG)randByte() - 128);
        Svec.vy = ((SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1]) - ((ULONG)randByte() - 128);
        Svec.vz = ((SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2]) - ((ULONG)randByte() - 128);
        EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);

        if (idx != 0)
        {
            Dist.vx = (SHORT)(Dir_vec.vx >> 3) + (SHORT)pCut->View_p[0];
            Dist.vy = (SHORT)(Dir_vec.vy >> 3) + (SHORT)pCut->View_p[1];
            Dist.vz = (SHORT)(Dir_vec.vz >> 3) + (SHORT)pCut->View_p[2];
            Svec.vx = Dist.vx - ((ULONG)randByte() * 2 - 256);
            Svec.vy = Dist.vy - ((ULONG)randByte() * 2 - 256);
            Svec.vz = Dist.vz - ((ULONG)randByte() * 2 - 256);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)randByte() * 2 - 256);
            Svec.vy = Dist.vy - ((ULONG)randByte() * 2 - 256);
            Svec.vz = Dist.vz - ((ULONG)randByte() * 2 - 256);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)randByte() * 2 - 256);
            Svec.vy = Dist.vy - ((ULONG)randByte() * 2 - 256);
            Svec.vz = Dist.vz - ((ULONG)randByte() * 2 - 256);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)randByte() * 2 - 256);
            Svec.vy = Dist.vy - ((ULONG)randByte() * 2 - 256);
            Svec.vz = Dist.vz - ((ULONG)randByte() * 2 - 256);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
            Svec.vx = Dist.vx - ((ULONG)randByte() * 2 - 256);
            Svec.vy = Dist.vy - ((ULONG)randByte() * 2 - 256);
            Svec.vz = Dist.vz - ((ULONG)randByte() * 2 - 256);
            EspCall(0x07, 0, 0, 0x2C8, 0, (MATRIX*)&GsIDMATRIX, &Svec);
        }
    }
}
