typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
#define ANGLE_360 4096
#define ANGLE_MASK (ANGLE_360 - 1)
#define DIV_S(res, num, den) ((res) = (num) / (den))
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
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
typedef struct PARTS_W
{
    UCHAR pad[0x48];
    MATRIX Workm;
} PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[0x76];
    SHORT Cdir_y;
    UCHAR pad1[0x198 - 0x78];
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad[0x38];
    SHORT gCutNo;
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* gCurrentRoom;
    UCHAR pad1[0x3C2C - (0x213C + 4)];
    ENEMY_WORK* pEnemy[34];
    UCHAR pad2[0x8600 - (0x3C2C + 34*4)];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGame;
#define G gGame
typedef struct DOOR_EX
{
    RCUT rcut;
    LONG dist;
    SHORT dir;
    USHORT dir_add;
    LONG dist_step;
    LONG py_add;
    LONG ry_add;
    LONG py;
    LONG ry;
    UCHAR cnt;
    UCHAR cnt_max;
    UCHAR rno;
    UCHAR flg;
    LONG cx;
    LONG cz;
    ULONG clear_time;
} DOOR_EX;
extern DOOR_EX Dworkext;
#define Dworkext Dworkext
INT ratan2(INT, INT);
INT SquareRoot0(INT);
/**
 * Initializes the door-transition work (Dworkext) from the current room cut and the player's position:
 * copies the cut's view data, computes the facing angle and XZ distance, then derives the per-frame
 * step and the vertical offsets used while the door animation runs. Called when a door transition
 * scene starts.
 */
VOID doorExRcut(VOID)
{
    RCUT* pRcut;            // room cut copied into Dworkext.rcut
    PARTS_W* pParts;        // player's root part
    MATRIX* pWork;          // player's world matrix
    LONG Cdir;              // player facing minus 300, added to dir to form dir_add
    LONG View_py;           // View_p[1], saved while it is zeroed for the XZ distance
    LONG View_ry;           // View_r[1], saved while it is zeroed for the XZ distance
    DOOR_EX* pEx;           // alias of Dworkext
    RCUT* pCut;             // &Dworkext.rcut

    pEx = &Dworkext;
    pRcut = (RCUT*)(G.SaveData.gCutNo * sizeof(RCUT) + (ULONG)G.gCurrentRoom->pRcut);
    pParts = G.pEnemy[0]->pSin_parts_ptr;
    pWork = &pParts->Workm;

    pEx->rcut = *pRcut;
    pCut = &Dworkext.rcut;

    Dworkext.dir = (USHORT)ratan2(Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2], Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0]) & ANGLE_MASK;
    Cdir = *(USHORT*)&G.pEnemy[0]->Cdir_y - 300;
    Dworkext.dir_add = (Dworkext.dir + Cdir) & ANGLE_MASK;
    if ((Dworkext.flg & 0x40) != 0)
    {
        Dworkext.dir_add += ANGLE_360;
    }

    View_py = Dworkext.rcut.View_p[1];
    View_ry = Dworkext.rcut.View_r[1];
    Dworkext.rcut.View_p[1] = 0;
    Dworkext.rcut.View_r[1] = 0;
    Dworkext.cx = Dworkext.rcut.View_r[0];
    Dworkext.cz = Dworkext.rcut.View_r[2];
    Dworkext.dist = SquareRoot0((Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0]) * (Dworkext.rcut.View_p[0] - Dworkext.rcut.View_r[0])
                                      + (Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2]) * (Dworkext.rcut.View_p[2] - Dworkext.rcut.View_r[2]));
    Dworkext.rcut.View_p[1] = View_py;
    Dworkext.rcut.View_r[1] = View_ry;

    if ((Dworkext.flg & 0x40) != 0)
    {
        Dworkext.dist_step = (Dworkext.dist - 2500) >> 1;
    }
    else
    {
        DIV_S(Dworkext.dist_step, Dworkext.dist - 2500, (LONG)Dworkext.cnt_max);
    }

    pEx->py = pCut->View_p[1];
    pEx->ry = pCut->View_r[1];
    pEx->py_add = pWork->t[1] + 400;
    pEx->py_add -= pCut->View_p[1];
    pEx->ry_add = pWork->t[1] - 200;
    pEx->ry_add -= pCut->View_r[1];
}
