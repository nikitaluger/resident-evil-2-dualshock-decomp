/* identical to func_800375C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;
    UCHAR pad[0x1F8 - 4];
} OBJ_MODEL_WORK;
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
    UCHAR pad1[0x76 - 0x44];
    SHORT Cdir_y;
    UCHAR pad2[0x84 - 0x78];
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    UCHAR pad3[0x1E4 - 0x108];
    OBJ_MODEL_WORK* pOn_om;
} ENEMY_WORK;
extern ENEMY_WORK gPlayerWork;
extern OBJ_MODEL_WORK gObjectModelWork[32];
extern OBJ_MODEL_WORK* g_objModelWorkTop;
extern SHORT gClimbUpProbeOfsById[20];
extern SHORT gClimbDownProbeOfsById[20];
extern LONG gScaCollisionFlg;
extern LONG gScaGroundInY;
#define Ground_in_flg gScaCollisionFlg
#define Ground_in_pos gScaGroundInY
#define ANGLE_45 512
#define SCA_FLOOR_HEIGHT 1800
#define SCA_PL 0x8000
#define SCA_PL 0x8000
#define SCA_GROUND(sc_id) ((ULONG)(sc_id) << 8)
#define SCA_GROUND_OM 0
#define SCA_HIT_CLIMB_BIT 0x02
#define SCA_HIT_DROP 0x04
#define GROUND_IN_SOLID 0x1
#define OM_ENABLED 1
#define OM_NO_COLLISION 2
#define OMD_CK_HEIGHT 1
#define PL_R1_MV_CLIMB 8
#define PL_R2_CLIMB_UP 0
#define PL_R2_CLIMB_DOWN 2
#define RNO_INIT 0
OBJ_MODEL_WORK* findClimbableObject(ENEMY_WORK* pEm);
ULONG checkOmAtdOverlap(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);
ULONG checkEnemyOverlapAtPos(VECTOR* pPos, ENEMY_WORK* pEm);
ULONG checkScaCollision(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);
LONG scaCheckCollision(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode);
void rotateVectorByDir(SHORT ang, SVECTOR* p0, SVECTOR* p1);
/**
 * Checks whether the player can climb up onto a ledge or drop down from one, probing the floor in
 * front of them and rejecting the move when another character or colliding object is in the way.
 * Starts the climb-up or climb-down action and returns 1 when a move begins, otherwise 0.
 */
ULONG checkPlayerClimb(ULONG Id)
{
    SVECTOR probeOfs;                      // probe offset from the player, rotated by the facing
    VECTOR probePos;                  // probe position
    register SHORT Cdir_y;           // player facing snapped to a quarter turn
    register OBJ_MODEL_WORK* pOm;    // object tested as a blocker of the drop
    register OBJ_MODEL_WORK* pOn_om; // climbable object in front of the player
    register ENEMY_WORK* pPlayer;        // the player
    SHORT hitUp;                       // Sca_ck_hit result at the climb target
    SHORT hitDown;                    // Sca_ck_hit result at the drop target
    SHORT savedY;                     // probe height saved while testing at the player's height

    pPlayer = &gPlayerWork;
    Cdir_y = (pPlayer->Cdir_y + ANGLE_45) & 0xFC00;

    // climb up
    if (pPlayer->nFloor < 0x1F)
    {
        probeOfs.vx = gClimbUpProbeOfsById[Id];
        probeOfs.vz = 0;
        rotateVectorByDir(Cdir_y, &probeOfs, &probeOfs);
        probePos.vx = probeOfs.vx + pPlayer->Pos_x;
        probePos.vy = pPlayer->Pos_y - SCA_FLOOR_HEIGHT;
        probePos.vz = probeOfs.vz + pPlayer->Pos_z;
        hitUp = checkScaCollision(&probePos, 0, 1 << pPlayer->nFloor, SCA_PL);
        pOn_om = findClimbableObject(pPlayer);
        hitUp &= SCA_HIT_CLIMB_BIT;
        // needs a hit or a climbable object in front, Sca_get_ground <= Add_pos.vy, GROUND_IN_SOLID
        // clear and no other character in the way
        if (((hitUp != 0) || (pOn_om != NULL)) && ((SHORT)scaCheckCollision(&probePos, pPlayer->Atd[0].At_w, SCA_PL, SCA_GROUND_OM) <= probePos.vy) && ((Ground_in_flg & GROUND_IN_SOLID) == 0) && (checkEnemyOverlapAtPos(&probePos, pPlayer) == 0))
        {
            if (pOn_om != NULL)
            {
                gPlayerWork.pOn_om = pOn_om;
            }
            else
            {
                gPlayerWork.pOn_om = NULL;
            }
            pPlayer->Routine_1 = PL_R1_MV_CLIMB;
            pPlayer->Routine_3 = RNO_INIT;
            pPlayer->Routine_2 = PL_R2_CLIMB_UP;
            return 1;
        }
    }

    // jump down
    probeOfs.vx = gClimbDownProbeOfsById[Id];
    probeOfs.vz = 0;
    rotateVectorByDir(Cdir_y, &probeOfs, &probeOfs);
    probePos.vx = probeOfs.vx + pPlayer->Pos_x;
    probePos.vz = probeOfs.vz + pPlayer->Pos_z;
    probePos.vy = pPlayer->Pos_y;
    probePos.vy = scaCheckCollision(&probePos, pPlayer->Atd[0].At_w, SCA_GROUND(pPlayer->Sc_id), SCA_GROUND_OM);
    if (Ground_in_pos < probePos.vy)
    {
        probePos.vy = Ground_in_pos;
    }
    hitDown = checkScaCollision(&probePos, 0, 1 << pPlayer->nFloor, SCA_GROUND(pPlayer->Sc_id));

    if (probePos.vy > pPlayer->Pos_y)
    {
        hitDown &= SCA_HIT_DROP;
        if (hitDown != 0 || pPlayer->pOn_om != NULL)
        {
            for (pOm = gObjectModelWork; pOm < g_objModelWorkTop; pOm++)
            {
                // live, colliding objects other than the one stood on block the drop
                if ((pOm->Be_flg & OM_ENABLED) != 0)
                {
                    if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
                    {
                        if (pOm != pPlayer->pOn_om)
                        {
                            if (checkOmAtdOverlap(&probePos, pOm, pPlayer->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            savedY = probePos.vy;
                            probePos.vy = pPlayer->Pos_y;
                            if (checkOmAtdOverlap(&probePos, pOm, pPlayer->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            probePos.vy = savedY;
                        }
                    }
                }
            }
            if (checkEnemyOverlapAtPos(&probePos, pPlayer) == 0)
            {
                if (pPlayer->pOn_om != NULL)
                {
                    pPlayer->pOn_om = NULL;
                }
                pPlayer->Routine_1 = PL_R1_MV_CLIMB;
                pPlayer->Routine_2 = PL_R2_CLIMB_DOWN;
                pPlayer->Routine_3 = RNO_INIT;
                return 1;
            }
        }
    }
    return 0;
}
