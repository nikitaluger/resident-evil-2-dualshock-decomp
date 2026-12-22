/* identical to func_80037940 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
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
typedef struct SCA_DATA { UCHAR pad[0x40]; } SCA_DATA;
typedef struct PARTS_W { UCHAR pad[0xAC]; } PARTS_W;
typedef struct OBJ_MODEL_WORK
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
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    ULONG Sca_info;
    SCA_DATA* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    UCHAR Push_cnt;
    UCHAR Free0;
    PARTS_W* pSin_parts_ptr;
    PARTS_W Parts;
} OBJ_MODEL_WORK;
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
    UCHAR pad1[0x76 - 0x50];
    SHORT Cdir_y;
    UCHAR pad2[0x84 - 0x78];
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    UCHAR pad3[0x1E4 - 0x108];
    OBJ_MODEL_WORK* pOn_om;
    UCHAR pad4[0x214 - 0x1E8];
    ULONG Free[12];
} ENEMY_WORK;
extern OBJ_MODEL_WORK gObjectModelWork[32];
extern OBJ_MODEL_WORK* g_objModelWorkTop;
extern ULONG gGameStatusFlag;
extern ENEMY_WORK* g_pEnemy;
extern USHORT gClimbSpeedById[32];
extern SHORT gEnemyClimbTable[4];
extern USHORT gDropProbeOfsByPlId[16];
extern SHORT gDropProbeOfsById[48];
extern LONG gScaCollisionFlg;
#define Ground_in_flg gScaCollisionFlg
#define ANGLE_45 512
#define SCA_FLOOR_HEIGHT 1800
#define SCA_GROUND(sc_id) ((ULONG)(sc_id) << 8)
#define SCA_GROUND_OM 0
#define SCA_HIT_CLIMB_BIT 0x02
#define SCA_HIT_DROP 0x04
#define SCA_SHERRY (1 << 11)
#define SCA_SPL (1 << 12)
#define GROUND_IN_SOLID 0x1
#define OM_ENABLED 1
#define OM_NO_COLLISION 2
#define OMD_CK_HEIGHT 1
#define PLD_COUNT 0x10
#define PLD_04 0x04
#define PL_R1_MV_CLIMB 8
#define PL_R1_SCE_CLIMB_WALK 22
#define PL_R1_SCE_CLIMB_RUN 24
#define PL_R1_SCE_DROP_WALK 23
#define PL_R1_SCE_DROP_RUN 25
#define PL_R2_CLIMB_UP 0
#define PL_R2_CLIMB_DOWN 2
#define DEST_WALK 4
#define RNO_INIT 0
#define STAT_SUB_PLAYER 0x10000000UL
#define IS_SHERRY_ID(id) (((id) == 0x0F) || ((id) == 0x45) || ((id) == 0x4F))
#define SplClimbDir(p) ((p)->Free[0])
OBJ_MODEL_WORK* func_80037EAC(ENEMY_WORK* pEm);
ULONG checkOmAtdOverlap(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);
ULONG checkEnemyOverlapAtPos(VECTOR* pPos, ENEMY_WORK* pEm);
ULONG checkScaCollision(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);
LONG scaCheckCollision(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode);
void rotateVectorByDir(SHORT ang, SVECTOR* p0, SVECTOR* p1);
/**
 * Checks for a climb-up or drop-down ledge in front of the player and, when possible, starts the
 * corresponding climb/drop routine.
 */
ULONG tryPlayerLedgeClimbOrDrop(ENEMY_WORK* pEm)
{
    SVECTOR probeOffset;          // probe offset from the enemy, rotated by the facing
    VECTOR probePos;      // probe position
    SHORT Cdir_y;        // enemy facing snapped to a quarter turn
    OBJ_MODEL_WORK* pOm; // object tested as a blocker of the drop
    ULONG Hit;           // Sca_ck_hit result at the probe position
    LONG savedProbeY;          // probe height saved while testing at the enemy's height

    Cdir_y = (pEm->Cdir_y + ANGLE_45) & 0xFC00;

    // climb up
    if (pEm->Id < PLD_COUNT)
    {
        probeOffset.vx = gClimbSpeedById[pEm->Id];
    }
    else
    {
        probeOffset.vx = gEnemyClimbTable[pEm->Id];
    }
    probeOffset.vz = 0;
    rotateVectorByDir(Cdir_y, &probeOffset, &probeOffset);
    probePos.vx = probeOffset.vx + pEm->Pos_x;
    probePos.vy = pEm->Pos_y - SCA_FLOOR_HEIGHT;
    probePos.vz = probeOffset.vz + pEm->Pos_z;

    if (IS_SHERRY_ID(pEm->Id))
    {
        Hit = checkScaCollision(&probePos, 0, 1 << pEm->nFloor, SCA_SHERRY);
    }
    else
    {
        Hit = checkScaCollision(&probePos, 0, 1 << pEm->nFloor, SCA_SPL);
    }

    if (((Hit & SCA_HIT_CLIMB_BIT) != 0) && (pEm->nFloor < 0x1F) && (probePos.vy >= (SHORT)scaCheckCollision(&probePos, pEm->Atd[0].At_w, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM)) && ((Ground_in_flg & GROUND_IN_SOLID) == 0) && (checkEnemyOverlapAtPos(&probePos, pEm) == 0))
    {
        if ((gGameStatusFlag & STAT_SUB_PLAYER) && (pEm == g_pEnemy))
        {
            pEm->Routine_1 = PL_R1_MV_CLIMB;
        }
        else if (pEm->Routine_1 == DEST_WALK)
        {
            pEm->Routine_1 = PL_R1_SCE_CLIMB_WALK;
        }
        else
        {
            pEm->Routine_1 = PL_R1_SCE_CLIMB_RUN;
        }
        pEm->Routine_2 = PL_R2_CLIMB_UP;
        pEm->Routine_3 = RNO_INIT;
    }
    else
    {
        // jump down
        if (pEm->Id < PLD_COUNT)
        {
            probeOffset.vx = gDropProbeOfsByPlId[pEm->Id];
        }
        else
        {
            probeOffset.vx = gDropProbeOfsById[pEm->Id];
        }
        probeOffset.vz = 0;
        rotateVectorByDir(Cdir_y, &probeOffset, &probeOffset);
        probePos.vx = probeOffset.vx + pEm->Pos_x;
        probePos.vz = probeOffset.vz + pEm->Pos_z;
        probePos.vy = pEm->Pos_y;
        probePos.vy = scaCheckCollision(&probePos, pEm->Atd[0].At_w, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM);

        if (IS_SHERRY_ID(pEm->Id))
        {
            Hit = checkScaCollision(&probePos, 0, 1 << pEm->nFloor, SCA_SHERRY);
        }
        else
        {
            Hit = checkScaCollision(&probePos, 0, 1 << pEm->nFloor, SCA_SPL);
        }

        if (probePos.vy <= pEm->Pos_y)
        {
            return 0;
        }
        if ((Hit & SCA_HIT_DROP) == 0)
        {
            return 0;
        }

        for (pOm = gObjectModelWork; pOm < g_objModelWorkTop; pOm++)
        {
            if ((pOm->Be_flg & OM_ENABLED) != 0)
            {
                if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
                {
                    if (pOm != pEm->pOn_om)
                    {
                        if (checkOmAtdOverlap(&probePos, pOm, pEm->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                        {
                            return 0;
                        }
                        savedProbeY = probePos.vy;
                        probePos.vy = pEm->Pos_y;
                        if (checkOmAtdOverlap(&probePos, pOm, pEm->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                        {
                            return 0;
                        }
                        probePos.vy = (SHORT)savedProbeY;
                    }
                }
            }
        }
        if (checkEnemyOverlapAtPos(&probePos, pEm) != 0)
        {
            goto Fail;
        }

        if ((gGameStatusFlag & STAT_SUB_PLAYER) && (pEm == g_pEnemy))
        {
            pEm->Routine_1 = PL_R1_MV_CLIMB;
        }
        else if (pEm->Routine_1 == DEST_WALK)
        {
            pEm->Routine_1 = PL_R1_SCE_DROP_WALK;
        }
        else
        {
            pEm->Routine_1 = PL_R1_SCE_DROP_RUN;
        }
        pEm->Routine_2 = PL_R2_CLIMB_DOWN;
        pEm->Routine_3 = RNO_INIT;
    }
    *(SHORT*)&SplClimbDir(pEm) = pEm->Cdir_y;
    return 1;

    // another character is in the way of the jump down
Fail:
    return 0;
}
