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
extern OBJ_MODEL_WORK gRoomObjects[32];
extern OBJ_MODEL_WORK* gRoomObjectsEnd;
extern SHORT gClimbUpProbeDistX[20];
extern SHORT gClimbDownProbeDist[20];
extern LONG gScaCollisionFlags;
extern LONG gScaGroundPos;
#define Ground_in_flg gScaCollisionFlags
#define Ground_in_pos gScaGroundPos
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
OBJ_MODEL_WORK* findAttackTarget(ENEMY_WORK* pEm);
ULONG Omd_in_check(VECTOR* pVec, OBJ_MODEL_WORK* pOm, LONG R, ULONG Flg);
ULONG checkEnemyOverlap(VECTOR* pPos, ENEMY_WORK* pEm);
ULONG Sca_ck_hit(VECTOR* pPos, LONG R, ULONG Floor, ULONG Flg);
LONG scaCheckFloor(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode);
void Rot_vector(SHORT ang, SVECTOR* p0, SVECTOR* p1);
/**
 * Checks whether the player can climb up or drop down at a ledge and, if so, starts the corresponding
 * climb movement state.
 */
ULONG plCheckLedgeMove(ULONG Id)
{
    SVECTOR Sv;                      // probe offset from the player, rotated by the facing
    VECTOR Add_pos;                  // probe position
    register SHORT Cdir_y;           // player facing snapped to a quarter turn
    register OBJ_MODEL_WORK* pOm;    // object tested as a blocker of the drop
    register OBJ_MODEL_WORK* pOn_om; // climbable object in front of the player
    register ENEMY_WORK* pPl;        // the player
    SHORT Hit;                       // Sca_ck_hit result at the climb target
    SHORT Hit_dn;                    // Sca_ck_hit result at the drop target
    SHORT Bak_y;                     // probe height saved while testing at the player's height

    pPl = &gPlayerWork;
    Cdir_y = (pPl->Cdir_y + ANGLE_45) & 0xFC00;

    // climb up
    if (pPl->nFloor < 0x1F)
    {
        Sv.vx = gClimbUpProbeDistX[Id];
        Sv.vz = 0;
        Rot_vector(Cdir_y, &Sv, &Sv);
        Add_pos.vx = Sv.vx + pPl->Pos_x;
        Add_pos.vy = pPl->Pos_y - SCA_FLOOR_HEIGHT;
        Add_pos.vz = Sv.vz + pPl->Pos_z;
        Hit = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, SCA_PL);
        pOn_om = findAttackTarget(pPl);
        Hit &= SCA_HIT_CLIMB_BIT;
        // needs a hit or a climbable object in front, Sca_get_ground <= Add_pos.vy, GROUND_IN_SOLID
        // clear and no other character in the way
        if (((Hit != 0) || (pOn_om != NULL)) && ((SHORT)scaCheckFloor(&Add_pos, pPl->Atd[0].At_w, SCA_PL, SCA_GROUND_OM) <= Add_pos.vy) && ((Ground_in_flg & GROUND_IN_SOLID) == 0) && (checkEnemyOverlap(&Add_pos, pPl) == 0))
        {
            if (pOn_om != NULL)
            {
                gPlayerWork.pOn_om = pOn_om;
            }
            else
            {
                gPlayerWork.pOn_om = NULL;
            }
            pPl->Routine_1 = PL_R1_MV_CLIMB;
            pPl->Routine_3 = RNO_INIT;
            pPl->Routine_2 = PL_R2_CLIMB_UP;
            return 1;
        }
    }

    // jump down
    Sv.vx = gClimbDownProbeDist[Id];
    Sv.vz = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.vx = Sv.vx + pPl->Pos_x;
    Add_pos.vz = Sv.vz + pPl->Pos_z;
    Add_pos.vy = pPl->Pos_y;
    Add_pos.vy = scaCheckFloor(&Add_pos, pPl->Atd[0].At_w, SCA_GROUND(pPl->Sc_id), SCA_GROUND_OM);
    if (Ground_in_pos < Add_pos.vy)
    {
        Add_pos.vy = Ground_in_pos;
    }
    Hit_dn = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, SCA_GROUND(pPl->Sc_id));

    if (Add_pos.vy > pPl->Pos_y)
    {
        Hit_dn &= SCA_HIT_DROP;
        if (Hit_dn != 0 || pPl->pOn_om != NULL)
        {
            for (pOm = gRoomObjects; pOm < gRoomObjectsEnd; pOm++)
            {
                // live, colliding objects other than the one stood on block the drop
                if ((pOm->Be_flg & OM_ENABLED) != 0)
                {
                    if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
                    {
                        if (pOm != pPl->pOn_om)
                        {
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            Bak_y = Add_pos.vy;
                            Add_pos.vy = pPl->Pos_y;
                            if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, OMD_CK_HEIGHT) != 0)
                            {
                                return 0;
                            }
                            Add_pos.vy = Bak_y;
                        }
                    }
                }
            }
            if (checkEnemyOverlap(&Add_pos, pPl) == 0)
            {
                if (pPl->pOn_om != NULL)
                {
                    pPl->pOn_om = NULL;
                }
                pPl->Routine_1 = PL_R1_MV_CLIMB;
                pPl->Routine_2 = PL_R2_CLIMB_DOWN;
                pPl->Routine_3 = RNO_INIT;
                return 1;
            }
        }
    }
    return 0;
}
