/* identical to func_80036710 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR pad1[0x84 - 0x50];
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    UCHAR pad2[0x154 - 0x108];
    USHORT Status_flg;
    UCHAR pad3[0x1E4 - 0x156];
    OBJ_MODEL_WORK* pOn_om;
    ULONG nOba;
    UCHAR pad4[0x214 - 0x1EC];
    ULONG Free[12];
} ENEMY_WORK;
typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR pad0[0x106 - 0x8];
    UCHAR nFloor;
    UCHAR pad1[0x154 - 0x107];
    USHORT Status_flg;
    UCHAR pad2[0x1E4 - 0x156];
    OBJ_MODEL_WORK* pOn_om;
    UCHAR pad3[0x21C - 0x1E8];
} PLAYER_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x214C];
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad1[0x39F0 - 0x2150];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad2[0x3A10 - 0x39F8];
    PLAYER_WORK Player;
    ENEMY_WORK* pEnemy[34];
    UCHAR pad3[0x413C - 0x3C2C - 34 * 4];
    OBJ_MODEL_WORK Ob_model[32];
    OBJ_MODEL_WORK* pObj_work_end;
} GLOBAL;
extern GLOBAL D_800CC1E8;
#define G D_800CC1E8
#define StopFlag(mask) (G.Stop_flg & (mask))
#define STOP_OM 0x08000000UL
#define STAT_OM_MOVE 0x2000UL
#define STATUS_FLG_BIT9 0x200U
#define STATUS_FLG_BIT10 0x400U
#define PL_R1_MV_WALK 1
#define PL_R1_MV_PUSH 10
#define OM_ENABLED 1
#define OM_NO_COLLISION 2
#define OM_PLAYER_PUSH 0x80
#define OM_MO 0x200
#define OM_BOX 2
#define OM_FALL_IDLE 0
#define OM_FALL_START 1
#define SCA_OM 0x4000
#define SCA_NO_PUSH 0x100
#define SCA_HIT_SOLID 0x01
#define SCA_HIT_DROP 0x04
#define OMA_CK_PUSH_EM 0
#define OMA_CK_PUSH_OM 1
#define OMA_CK_HIT_ONLY 2
#define EM_BE_ENABLED 1
VOID func_80035994(VOID);
VOID func_80038B84(ENEMY_WORK* pEm);
VOID updateObjectModelFall(OBJ_MODEL_WORK* pOm);
VOID func_80036E30(OBJ_MODEL_WORK* pOm);
ULONG func_80036EF8(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg);
ULONG func_80037450(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);
VOID func_80037F60(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);
ULONG func_8004C658(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Exclude);
VOID func_80036C5C(OBJ_MODEL_WORK* pOm);
ULONG func_80037258(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);
#define OM_FALL_DROP 2
#define OM_FALL_BOUNCE 3
#define OM_FALL_SETTLE 4
#define OM_FALL_TIP_FRAMES 13
#define ANGLE_90 1024
#define RNO_INIT 0
extern SHORT gObjFallPosSpd;
extern SHORT gObjFallPosSpdAdd;
extern SHORT gObjFallDirSpd;
extern SHORT gObjFallDirSpdAdd;
extern SHORT gObjFallSpeed;
extern SHORT gObjFallDirSum;
extern SHORT gObjFallGround;
extern SVECTOR gObjFallAddDir;
extern UCHAR gObjFallInWaterFlg;
extern SHORT gObjModelFallDirX;
extern SHORT gObjFallDirZ;
#define Pos_spd gObjFallPosSpd
#define Pos_spd_add gObjFallPosSpdAdd
#define Dir_spd gObjFallDirSpd
#define Dir_spd_add gObjFallDirSpdAdd
#define Fall_spd gObjFallSpeed
#define Dir_sum gObjFallDirSum
#define Ground gObjFallGround
#define Add_dir gObjFallAddDir
#define In_water_flg gObjFallInWaterFlg
LONG scaCheckCollision();
VOID calcRotationAngles(LONG* pPos, SHORT* pDir, MATRIX* pM, SVECTOR* Add_dir);
/**
 * Advances an object model through its fall/tip sequence, applying horizontal slide and rotation,
 * checking ground/water contact, then bouncing and settling it on the floor.
 */
VOID updateObjectModelFall(OBJ_MODEL_WORK* pOm)
{
    VECTOR Water_pos;          // write-only

    switch (pOm->Routine_0)
    {
    case OM_FALL_IDLE:
        return;

    case OM_FALL_START:
        Dir_sum = 0;
        Pos_spd = Pos_spd_add = 13;

        Dir_spd = 0;
        Dir_spd_add = 8;
        Add_dir.vx = 0;
        Add_dir.vy = 0;
        Add_dir.vz = 0;
        Fall_spd = 0;
        In_water_flg = 0;
        pOm->Routine_0 = OM_FALL_DROP;
        pOm->Routine_1 = RNO_INIT;
        // fall through

    case OM_FALL_DROP:
        pOm->Pos_x += Pos_spd * gObjModelFallDirX;
        pOm->Pos_z += Pos_spd * gObjFallDirZ;

        if (Dir_sum < ANGLE_90)
        {
            Dir_sum += Dir_spd;
            if (Dir_sum > ANGLE_90)
            {
                Dir_spd += ANGLE_90 - Dir_sum;
            }

            Add_dir.vx = Dir_spd * -gObjFallDirZ;
            Add_dir.vz = gObjModelFallDirX * Dir_spd;
        }
        else
        {
            Add_dir.vx = Add_dir.vz = 0;
        }
        Dir_spd += Dir_spd_add;
        Pos_spd += Pos_spd_add;

        pOm->Routine_1++;
        if (pOm->Routine_1 >= OM_FALL_TIP_FRAMES)
        {
            Pos_spd_add = 0;

            pOm->Pos_y += Fall_spd;
            Fall_spd += 160;

            if (pOm->Routine_1 == OM_FALL_TIP_FRAMES)
            {
                // three arguments only (SCA_TU_GROUND_ALT_DECL declaration): Mode is never set
                Ground = scaCheckCollision((VECTOR*)pOm->Atd, 450, SCA_OM);
                pOm->Old_x = pOm->Pos_x;
                pOm->Old_z = pOm->Pos_z;
                pOm->nFloor = Ground / -1800;
            }

            if (In_water_flg == 0 && pOm->Water)
            {
                if (pOm->Water < pOm->Pos_y)
                {
                    In_water_flg = 1;

                    Water_pos.vy = pOm->Pos_y;
                    Water_pos.vx = pOm->Pos_x + 900;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z + 225;

                    Water_pos.vz = pOm->Pos_z - 225;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x + 225;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x - 225;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x - 900;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z + 225;

                    Water_pos.vz = pOm->Pos_z - 225;

                    Water_pos.vz = pOm->Pos_z - 900;
                }
            }

            if (Ground < pOm->Pos_y)
            {
                pOm->Pos_y = Ground;

                pOm->Routine_0 = OM_FALL_BOUNCE;
            }

            break;
        }
        else
        {
            pOm->Pos_y += (SHORT)(Pos_spd / 3);
        }
        break;

    case OM_FALL_BOUNCE:     // bounce up
        pOm->Pos_y -= 30;
        pOm->Pos_x += gObjModelFallDirX * 20;
        pOm->Pos_z += gObjFallDirZ * 20;

        Add_dir.vx = -(gObjFallDirZ * 30);
        Add_dir.vz = gObjModelFallDirX * 30;

        pOm->Routine_0++;
        break;

    case OM_FALL_SETTLE:     // settle
        pOm->Pos_y += 30;
        pOm->Pos_x += gObjModelFallDirX * 20;
        pOm->Pos_z += gObjFallDirZ * 20;
        Add_dir.vx = gObjFallDirZ * 30;
        Add_dir.vz = -(gObjModelFallDirX * 30);

        pOm->Routine_0 = OM_FALL_IDLE;
    }

    calcRotationAngles(&pOm->Pos_x, &pOm->Cdir_x, (MATRIX*)pOm->M, &Add_dir);
}
