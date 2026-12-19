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

extern GLOBAL_WORK D_800CC1A0;
#define G D_800CC1A0

UCHAR func_8004AA90(SHORT, SHORT);
VOID func_8004AB38(UCHAR, UCHAR, SHORT, SHORT);
ULONG func_80050830(VECTOR *, VECTOR *, ULONG, ULONG);

#define STATUS_FLG_ROOT_CK 0x800
#define EM_TYPE_ROOTCK_OFF 0x1000
#define EM_TYPE_SCE_FLG 0x4000
#define SCA_ESP 0x2000
#define SCA_LINE_3D 1

UCHAR func_8004A7E0(ENEMY_WORK* pEm, VECTOR* Dest, UCHAR Dest_area, UCHAR Mode)
{
    UINT from_area;
    UCHAR to_area;
    UINT area;
    ULONG line_hit;
    UCHAR cnt;
    SHORT* pBlock;
    LONG target_x;
    LONG target_z;

    if ((pEm->Root_ck_cnt & 0x7F) == 0)
    {
        pEm->Root_ck_cnt |= 7;
    }
    cnt = pEm->Root_ck_cnt - 1;
    pEm->Root_ck_cnt = cnt;
    if ((cnt & 0x80) == 0)
    {
        pEm->Status_flg &= ~STATUS_FLG_ROOT_CK;
        line_hit = func_80050830((VECTOR*)((INT)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t), (VECTOR*)((INT)G.Player.pSin_parts_ptr[G.Player.Neck_no].Workm.t), SCA_ESP, SCA_LINE_3D);
        if (line_hit == 0)
        {
            pEm->Status_flg |= STATUS_FLG_ROOT_CK;
        }
    }

    if ((pEm->Type & EM_TYPE_ROOTCK_OFF) != 0)
    {
        pEm->Dest_x = (SHORT)Dest->vx;
        pEm->Dest_z = (SHORT)Dest->vz;
        return 2;
    }
    if (((pEm->Type & EM_TYPE_SCE_FLG) != 0) || ((pEm->Root_ck_cnt & 0x80) != 0))
    {
        return 2;
    }
    from_area = (UCHAR)func_8004AA90((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z);
    target_x = Dest->vx;
    target_z = Dest->vz;
    to_area = (UCHAR)func_8004AA90((SHORT)Dest->vx, (SHORT)Dest->vz);
    area = to_area;
    if (((from_area != 0xFF) && (area != 0xFF)) || (Mode != 0))
    {
        if (Mode != 0)
        {
            area = Dest_area;
            pBlock = (G.pRoom)->pBlock + area * 6;
            target_x = (pBlock[2] + pBlock[4]) >> 1;
            target_z = (pBlock[3] + pBlock[5]) >> 1;
        }
        if (from_area == area)
        {
            pEm->Dest_x = (SHORT)target_x;
            pEm->Dest_z = (SHORT)target_z;
            return 1;
        }
        if ((G.pEm)->Root_ck_cnt != 0)
        {
            return 2;
        }
        func_8004AB38(from_area, (UCHAR)area, (SHORT)target_x, (SHORT)target_z);
        return 1;
    }
}
