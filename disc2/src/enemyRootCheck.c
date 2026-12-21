/* identical to func_8004A808 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned int ULONG;
typedef int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void

typedef struct { LONG vx; LONG vy; LONG vz; } VECTOR;

typedef struct {
    u8 pad[0x5C];
    LONG t[3];
    u8 pad2[0x44];
} PARTS_MATRIX;

typedef struct {
    PARTS_MATRIX Workm;
} PARTS_W;

typedef struct {
    u8 pad0[0x38];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    u8 pad44[0x10E - 0x44];
    USHORT Type;
    u8 pad110[0x150 - 0x110];
    UCHAR Root_ck_cnt;
    u8 pad151[0x154 - 0x151];
    USHORT Status_flg;
    u8 pad156[0x198 - 0x156];
    PARTS_W *pSin_parts_ptr;
    u8 pad19C[0x1C1 - 0x19C];
    UCHAR Neck_no;
    u8 pad1C2[0x1C4 - 0x1C2];
    SHORT Dest_x;
    SHORT Dest_z;
} ENEMY_WORK;

typedef struct {
    u8 pad[0x38];
    SHORT *pBlock;
} ROOM_WORK;

typedef struct {
    u8 pad0[0x198];
    PARTS_W *pSin_parts_ptr;
    u8 pad19C[0x1C1 - 0x19C];
    UCHAR Neck_no;
} PLAYER_PART;

typedef struct {
    u8 pad0[0x213C];
    ROOM_WORK *pRoom;
    u8 pad2140[8];
    ENEMY_WORK *pEm;
    u8 pad214C[0x3A10 - 0x214C];
    PLAYER_PART Player;
} GLOBAL_WORK;

extern GLOBAL_WORK gGpuWork;
#define G gGpuWork

UCHAR getAreaNoAt(SHORT, SHORT);
VOID routeEnemyDest(UCHAR, UCHAR, SHORT, SHORT);
ULONG scaCheckLine(VECTOR *, VECTOR *, ULONG, ULONG);

#define STATUS_FLG_ROOT_CK 0x800
#define EM_TYPE_ROOTCK_OFF 0x1000
#define EM_TYPE_SCE_FLG 0x4000
#define SCA_ESP 0x2000
#define SCA_LINE_3D 1

/**
 * Enemy root check. Every few frames it tests the line between the enemy's neck and the player's neck
 * and sets the root-check status bit when the line is blocked. It then chooses the enemy's
 * destination: the given point, or the centre of the requested room area, routing through connected
 * areas when the enemy and target are in different rooms. Returns 1 when a destination was set and 2
 * when it was skipped.
 */
UCHAR enemyRootCheck(ENEMY_WORK* pEm, VECTOR* pDest, UCHAR destArea, UCHAR mode)
{
    UINT fromArea;
    UCHAR toArea;
    UINT areaNo;
    ULONG lineHit;
    UCHAR rootCkCnt;
    SHORT* pBlock;
    LONG targetX;
    LONG targetZ;

    if ((pEm->Root_ck_cnt & 0x7F) == 0)
    {
        pEm->Root_ck_cnt |= 7;
    }
    rootCkCnt = pEm->Root_ck_cnt - 1;
    pEm->Root_ck_cnt = rootCkCnt;
    if ((rootCkCnt & 0x80) == 0)
    {
        pEm->Status_flg &= ~STATUS_FLG_ROOT_CK;
        lineHit = scaCheckLine((VECTOR*)((INT)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t), (VECTOR*)((INT)G.Player.pSin_parts_ptr[G.Player.Neck_no].Workm.t), SCA_ESP, SCA_LINE_3D);
        if (lineHit == 0)
        {
            pEm->Status_flg |= STATUS_FLG_ROOT_CK;
        }
    }

    if ((pEm->Type & EM_TYPE_ROOTCK_OFF) != 0)
    {
        pEm->Dest_x = (SHORT)pDest->vx;
        pEm->Dest_z = (SHORT)pDest->vz;
        return 2;
    }
    if (((pEm->Type & EM_TYPE_SCE_FLG) != 0) || ((pEm->Root_ck_cnt & 0x80) != 0))
    {
        return 2;
    }
    fromArea = (UCHAR)getAreaNoAt((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z);
    targetX = pDest->vx;
    targetZ = pDest->vz;
    toArea = (UCHAR)getAreaNoAt((SHORT)pDest->vx, (SHORT)pDest->vz);
    areaNo = toArea;
    if (((fromArea != 0xFF) && (areaNo != 0xFF)) || (mode != 0))
    {
        if (mode != 0)
        {
            areaNo = destArea;
            pBlock = (G.pRoom)->pBlock + areaNo * 6;
            targetX = (pBlock[2] + pBlock[4]) >> 1;
            targetZ = (pBlock[3] + pBlock[5]) >> 1;
        }
        if (fromArea == areaNo)
        {
            pEm->Dest_x = (SHORT)targetX;
            pEm->Dest_z = (SHORT)targetZ;
            return 1;
        }
        if ((G.pEm)->Root_ck_cnt != 0)
        {
            return 2;
        }
        routeEnemyDest(fromArea, (UCHAR)areaNo, (SHORT)targetX, (SHORT)targetZ);
        return 1;
    }
}
