/* identical to func_80046304 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef unsigned int UINT;
typedef int INT;
typedef char CHAR;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef void (*CODE_PTR)();

typedef struct PARTS_W
{
    ULONG Be_flg;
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
    UCHAR Parts_no;
    SCHAR Timer1;
    CHAR Timer2;
    UCHAR Sabun_flg;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
    SHORT Sabun_cnt0;
    SHORT Timer0;
    SHORT Timer3;
    ULONG* pSa_dat_head;
    SHORT Size_x;
    SHORT Size_y;
    SHORT Size_z;
    SHORT dummy03;
    ULONG* pOya_parts;
    SHORT Free[10];
} PARTS_W;

typedef struct PARTS_BOW_FREE_WORK
{
    UCHAR R_0;
    UCHAR Hit_no;
    SHORT Dir_y;
    struct ENEMY_WORK* pAe;
} PARTS_BOW_FREE_WORK;

typedef struct
{
    LONG X, Y, Z;
    USHORT W, D;
    SHORT Ofs_x, Ofs_z, Ofs_y;
    USHORT At_w, At_d, At_h;
    SHORT Atw_x, Atw_z;
} AT_DATA;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;                   // EM_BE_* state bits
    UCHAR Routine_0;                // routine state byte 0; the four routine bytes are often written as one word
    UCHAR Routine_1;                // routine state byte 1
    UCHAR Routine_2;                // routine state byte 2
    UCHAR Routine_3;                // routine state byte 3
    UCHAR Id;                       // enemy id, EMD_xx
    UCHAR Sc_id;                    // collision id; SCA_GROUND(Sc_id) is the Sca_get_ground mask (GAME.C)
    UCHAR At_obj_no;                // index into G.Ob_model of the attached object model, 0xFF none
    UCHAR At_sce_no;                // attached AOT scene id
    UCHAR Work_no;                  // work number; Set_enemy_work stores its slot-scan countdown, not the G.pEnemy index
    UCHAR At_em_no;                 // Work_no of the enemy whose Oba check last hit this one, 0xFF none
    USHORT At_em_flg;               // set by Oba_ck_em2: AT_EM_BIT(no) for each G.pEnemy work that pushed this one
    ULONG Attribute;                // MODEL_WORK attribute flags; the struct is cast to MODEL_WORK* from here
    ULONG* pTmd;                    // GT3 TMD header
    ULONG* pPacket;                 // GT3 primitive packet buffer
    ULONG* pTmd2;                   // GT4 TMD header
    ULONG* pPacket2;                // GT4 primitive packet buffer
    SHORT M[3][3];                  // rotation matrix
    LONG Pos_x;                     // world position x
    LONG Pos_y;                     // world position y
    LONG Pos_z;                     // world position z
    SHORT Old_x;                    // previous-frame world position x
    SHORT Old_y;                    // previous-frame world position y
    SHORT Old_z;                    // previous-frame world position z
    SHORT Old_x2;                   // previous-frame Atd[0].X (GAME.C)
    SHORT Old_y2;                   // previous-frame Atd[0].Y
    SHORT Old_z2;                   // previous-frame Atd[0].Z
    USHORT dummy00;                 // pad
    MATRIX Workm;                   // working matrix
    SHORT Cdir_x;                   // facing direction x
    SHORT Cdir_y;                   // facing direction y (heading)
    SHORT Cdir_z;                   // facing direction z
    USHORT dummy01;                 // pad
    ULONG Poly_rgb;                 // packed polygon color
    ULONG* pSuper;                  // parent matrix the parts are superimposed on
    AT_DATA Atd[4];                 // attack / hit-detection boxes
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // CLUT
    UCHAR nFloor;                   // floor number
    UCHAR Parts_num;                // number of parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;              // Kan (joint) table of the current motion
    SHORT Water;                    // water surface y under this enemy, 0 not in water
    USHORT Type;                    // bits 0-11: per-overlay motion sub-type; high bits: EM_TYPE_* flags
    ULONG Sca_info;                 // SCA_HIT_* bits from Sca_ck_hit (bit 0 SCA_HIT_SOLID: hit); the player also holds a second set in the high word
    struct SCA_DATA* pSca_hit_data; // SCA data currently collided with
    SHORT Sca_old_x;                // previous SCA check position x
    SHORT Sca_old_z;                // previous SCA check position z
    MATRIX Super_matrix;            // superimposed-model world matrix
    SVECTOR Super_vector;           // superimposed-model world offset
    SHORT Spd_x;                    // movement speed x
    SHORT Spd_y;                    // movement speed y
    SHORT Spd_z;                    // movement speed z
    UCHAR In_screen;                // only ever cleared
    UCHAR Model_Tex_type;           // not accessed by name
    UCHAR Move_no;                  // motion number
    UCHAR Move_cnt;                 // frame within the motion
    UCHAR Hokan_flg;                // interpolation frames of the motion change
    UCHAR Mplay_flg;                // fourth byte of the motion word; not accessed by name
    UCHAR Root_ck_cnt;              // Root_ck countdown; with bit 7 set Root_ck skips the line-of-sight test and routing
    SCHAR D_life_u;                 // upper hit-zone life, lowered by weapon SubDamage and held at -1 once negative
    SCHAR D_life_c;                 // center hit-zone life
    SCHAR D_life_d;                 // lower hit-zone life
    USHORT Status_flg;              // STATUS_FLG_* bits; same slot as PLAYER_WORK.Status_flg
    SHORT Life;                     // current life
    SHORT Timer0;                   // work timer 0
    SHORT Timer1;                   // work timer 1
    SHORT Fpos_x;                   // front point x, set by Set_front_pos
    SHORT Fpos_y;                   // not written by Set_front_pos; SELECT.C uses it as a target Cdir_y
    SHORT Fpos_z;                   // front point z, set by Set_front_pos
    SHORT Max_life;                 // maximum life
    SHORT Base_pos_x;               // base position x (Set_base_pos)
    SHORT Base_pos_y;               // base position y
    SHORT Base_pos_z;               // base position z
    CHAR Timer2;                    // work timer 2
    SCHAR Timer3;                   // work timer 3
    ULONG* pKage_work;              // shadow slot (KAGE_WORK)
    SHORT Neck_point_x;             // neck target point x; a turn counter under NECK_FLG_YAW_TURN_AWAY and NECK_FLG_PITCH_TURN_AWAY
    SHORT Neck_point_y;             // neck target point y; a target angle under the two TURN_AWAY modes
    SHORT Neck_point_z;             // neck target point z; a set-up flag under the two TURN_AWAY modes
    SHORT Size;                     // model scale, applied by Joint_trans2 while EM_BE_JOINT_EXTRA is set
    ULONG* pNow_seq;                // current Seq frame word (MoveFlag), bits in FLAG\FLAG_ANIM.H
    ULONG* pSeq_t_ptr;              // Seq table of the current motion
    ULONG* pSub0_kan_t_ptr;         // sub-motion 0 Kan table
    ULONG* pSub0_seq_t_ptr;         // sub-motion 0 Seq table
    ULONG* pSub1_kan_t_ptr;         // sub-motion 1 Kan table
    ULONG* pSub1_seq_t_ptr;         // sub-motion 1 Seq table
    ULONG* pRoom_kan_t_ptr;         // room motion Kan table (Rbj_set)
    ULONG* pRoom_seq_t_ptr;         // room motion Seq table (Rbj_set)
    struct PARTS_W* pSin_parts_ptr; // body-part work array, one PARTS_W per joint
    ULONG* pParts_tmd;              // not accessed by name
    ULONG* pParts_packet;           // not accessed by name
    ULONG* pM_char_ptr;             // mirror-image parts work
    ULONG* pM_option_tmd;           // not accessed by name
    ULONG* pM_option_packet;        // not accessed by name
    ULONG* pM_Kage_work;            // not accessed by name
    ULONG* pEnemy_ptr;              // linked work: a grabber, Rot_neck_em's look-at target or the parent enemy
    ULONG* pEnemy_neck;             // Rot_neck's look-at target work
    ULONG* pSa_dat;                 // morph (SA) data
    UCHAR Neck_flg;                 // NECK_FLG_* neck mode bits; same slot as PLAYER_WORK.Neck_flg
    UCHAR Neck_no;                  // neck part index
    SHORT Ground;                   // ground height under this enemy
    SHORT Dest_x;                   // destination x
    SHORT Dest_z;                   // destination z
    USHORT Down_cnt;                // only ever cleared
    UCHAR At_hit_flg;               // not accessed by name
    UCHAR Set_flg_no;               // G.SaveData.Room_flg number turned on when a scripted move finishes (SPL_SCE.C)
    USHORT Sce_flg;                 // scripted-move options, SCE_FLG_*
    UCHAR Em_set_flg;               // enemy-dead flag number of the placement (Em_dead_flg_on)
    UCHAR Model_type;               // MODEL_TYPE_* model options
    USHORT Damage_flg;              // low byte: DAMAGE_FLG_* hit-angle class; high byte: the caller's hit_flg payload
    UCHAR Damage_no;                // current damage reaction number
    UCHAR Damage_cnt;               // see DAMAGE_CNT_*; weapon hit checks skip the work while nonzero
    SHORT Sce_free0;                // script word 0; scripted moves: Cdir_y step per motion frame, turn rate of walk/run/back/turn; else per overlay
    SHORT Sce_free1;                // script word 1; scripted moves: added to Cdir_y when the motion ends; else per overlay
    SHORT Sce_free2;                // script word 2; Plc_dest: Root_ck target x; else per overlay
    SHORT Sce_free3;                // script word 3; Plc_dest: Root_ck target z; else per overlay
    SHORT Spl_flg;                  // only ever cleared
    SHORT Parts0_pos_y;             // 4.12 scale JOINT.C applies to the motion's root y position
    struct SCA_DATA* pT_xz;         // not accessed by name
    struct OBJ_MODEL_WORK* pOn_om;  // object model this enemy stands on
    ULONG nOba;                     // number of Atd[] boxes used by the Oba checks
    UCHAR Attw_timer;               // attack-work timer
    UCHAR Attw_seq_no;              // attack-work sequence number
    SHORT Eff_at_r;                 // extra target radius; a quarter widens a weapon's attack box (PL_WEP.C)
    ULONG L_pl;                     // XZ distance to the player
    ULONG L_spl;                    // SplDist and SplRank; SPL_AUTO.C sets L_SPL_RANK1..3
    SHORT Dir_spl;                  // direction to the sub-player
    CHAR Se_type;                   // sound type, copied from the placement's Sound_flg
    UCHAR Area_no;                  // not accessed by name
    ULONG Tmp_routine;              // saved routine word
    struct PARTS_W* pDamage_work;   // bow part that hit this enemy (PL_WEP2.C)
    CODE_PTR pTbefore_func;         // callback run by the GAME.C draw loop before Joint_trans2
    CODE_PTR pTafter_func;          // callback run by the GAME.C draw loop after the enemy is drawn
    SHORT Spd_base_x;               // base movement speed x
    SHORT Spd_base_y;               // base movement speed y
    SHORT Spd_base_z;               // base movement speed z
    SHORT Kage_ofs;                 // player shadow offset along the facing (GAME.C)
    ULONG Free[12];                 // overlay work: its EMxx_FREE struct starts at Free[1]; partner: SplClimbDir is Free[0], SPL_FREE starts at Free[1]
    UCHAR Stride_pad[4];            // pads the struct to 0x248, the slot size in the enemy-work region; never read
} ENEMY_WORK;

#define PartsBow(pParts) ((PARTS_BOW_FREE_WORK*)(pParts)->Free)
#define ONE 4096
#define PARTS_BE_PRESENT (1UL << 0)
#define PARTS_BE_KEEP_WORKM (1UL << 6)
#define PLD_0E 0x0E

VOID func_8002CE94(MATRIX*, MATRIX*, MATRIX*);
#define CompM func_8002CE94


typedef struct ATTACK_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;
typedef struct BOW_HIT_PARTS
{
    UCHAR Hit0_parts;
    UCHAR Hit0_ren4;
    UCHAR Hit1_parts;
    UCHAR Hit1_ren4;
    UCHAR Hit2_parts;
    UCHAR Hit2_ren4;
    UCHAR Hit3_parts;
    UCHAR Hit3_ren4;
} BOW_HIT_PARTS;
typedef struct SAVE_DATA_PART
{
    UCHAR pad[0x234];
    SHORT Stage_no;
} SAVE_DATA_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x8400];
    SAVE_DATA_PART SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
extern BOW_HIT_PARTS gBowHitParts[48];
#define Pl_bow_hit_parts gBowHitParts
extern SHORT gBowRoom509Rect[4];
#define Bow_Room509 gBowRoom509Rect
extern LONG gScaCollisionFlg;
#define Ground_in_flg gScaCollisionFlg
extern LONG gScaCeiling;
#define Ceiling gScaCeiling
#define PARTS_BE_PRESENT (1UL << 0)
#define PARTS_BE_KEEP_WORKM (1UL << 6)
#define PARTS_BE_SCALE_SIZE (1UL << 10)
#define PARTS_BE_CUT_CK (1UL << 15)
#define PLD_0E 0x0E
#define EMD_21 0x21
#define EMD_23 0x23
#define EMD_26 0x26
#define EMD_36 0x36
#define ITEM_12 12
#define SE_BANK_ARMS 1
#define SE_3D 1
#define SE_BANK_SFT 24
#define SE_NO_SFT 16
#define SE_BANK(bank) ((bank) << SE_BANK_SFT)
#define SE_NO(no) ((no) << SE_NO_SFT)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SoundEffect(bank, no, mode, pVec) soundEffect(SE_STAD(bank, no, mode), pVec)
#define STAGE_5 4
#define ROOM_509 9
#define GetStageRoom(stage, room) (((room) << 16) | (stage))
#define ANGLE_360 4096
#define ANGLE_270 (ANGLE_360 * 3 / 4)
#define ANGLE_180 (ANGLE_360 / 2)
#define ANGLE_90 (ANGLE_360 / 4)
#define ANGLE_MASK (ANGLE_360 - 1)
#define SCA_ESP (1 << 13)
#define SCA_GROUND_OM 0
#define EM_BE_NO_STUCK_EFFECT (1UL << 16)
#define EM_BE_EFF_CLUT_SHIFT 19
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define ESP_TYPE(move, clut) (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCallT(id, type, mag, dir_y, pmat, svec) espCall(ESP_BIT(id, type, mag), dir_y, pmat, svec)
#define BowParts PartsBow(pP_ptr)
#define PartsBow(pParts) ((PARTS_BOW_FREE_WORK*)(pParts)->Free)
INT randByte(VOID);
LONG scaCheckCollision(VECTOR* pPos, LONG R, ULONG Att, ULONG Mode);
MATRIX* RotMatrix(SVECTOR* v, MATRIX* m);
VOID func_8008D8EC(MATRIX* a, MATRIX* b);
VOID mulMatrix(MATRIX* a, MATRIX* b, MATRIX* c);
VOID ApplyMatrix(MATRIX* a, SVECTOR* b, SVECTOR* c);
ULONG isqrt(LONG x);
ENEMY_WORK* findNearestActorInCone(VECTOR* pV, SHORT Cdir_y, ULONG Lim, SHORT Dir);
ULONG findBowHitPart(ENEMY_WORK* pTa, MATRIX* pM, BOW_HIT_PARTS* pBow_t);
VOID dirToRotation(SVECTOR* pTs, SVECTOR* pRot);
LONG checkAngleDiff(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT* pDir);
ENEMY_WORK* CheckEnemyWeaponHit(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no);
LONG getGroundHeight(LONG Pos_x, LONG Pos_z);
ULONG espCall(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);
ULONG checkPointInRectXZ(VECTOR* pV, SHORT* pPxzhw);
VOID calcRelativeMatrix(MATRIX* a, MATRIX* b, MATRIX* c);
VOID soundEffect(ULONG bits, VECTOR* pVec);
/**
 * Updates the player's bow arrow part slots: launches arrows, steers them toward targets, handles
 * ground/water/bounds hits, and attaches stuck arrows to hit enemies.
 */
VOID updatePlayerBowProjectiles(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;       // arrow part being updated
    register PARTS_W* pP_tgt;       // homing target's hit part
    register PARTS_W* pO;           // part 0xB on removal (case 4), the hit enemy's part in cases 5-6
    register ULONG loop_cnt = 6;    // arrow slots left
    SVECTOR spd_vec;                // scratch: launch and wobble angles, velocities, effect offsets
    SVECTOR dpos_vec;               // this frame's position delta, added to the arrow's Workm translation
    MATRIX mtx_rot;                 // launch rotation
    UCHAR add_flg = 1;              // 0 undoes the flight step on a launch frame; never reset, so later slots do not move either
    SVECTOR dir_vec;                // vector toward the target's hit part (divided by 8 in flight)
    SVECTOR dead_vec;               // unused, keeps the stack layout
    SVECTOR ang_tgt;                // Bow_3D: angle toward the homing target
    SVECTOR ang_cur;                // Bow_3D: arrow's current angle (from dpos_vec)
    SHORT goto_out;                 // Goto_pro's new direction
    register SHORT water_h;         // Water_ck height, for the splash check
    register ULONG rng_no;          // hit-part index (Bow_goto_parts_no), a distance scratch in case 5
    register ENEMY_WORK* pTgt;      // homing target enemy

    // the initialiser is block-copied from .rdata
    ATTACK_WORK atk_wk = { -500, 0, 375, 25 };    // attack box passed to Pos_em_at_ck

    pP_ptr = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == PLD_0E)
    {
        pP_ptr = pEm->pSin_parts_ptr + 0x11;
    }

    do
    {
        if (BowParts->R_0 != 0xFF)
        {
            switch (BowParts->R_0)
            {
            case 0:
                pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM | PARTS_BE_CUT_CK;
                BowParts->R_0 = 1;
                pP_ptr[1].Be_flg |= PARTS_BE_CUT_CK;

                pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
                pP_ptr->Size_x = ONE;
                pP_ptr->Size_y = 8192;
                pP_ptr->Size_z = ONE;
                pP_ptr[1].Be_flg |= PARTS_BE_SCALE_SIZE;
                pP_ptr[1].Size_x = ONE;
                pP_ptr[1].Size_y = 8192;
                pP_ptr[1].Size_z = ONE;

                pP_ptr->Timer0 = 10;
                pP_ptr->Timer1 = 0;
                pP_ptr->Timer2 = 0;

                spd_vec.vx = 0;
                spd_vec.vz = 20 - (randByte() & 1) * 40;
                if (pP_ptr->Pos_z == -100)
                {
                    spd_vec.vx = 100;
                    spd_vec.vz = 30 - (randByte() & 1) * 60;
                }
                if (pP_ptr->Pos_z == 100)
                {
                    spd_vec.vx = -100;
                    spd_vec.vz = 30 - (randByte() & 1) * 60;
                }

                spd_vec.vy = 0;
                RotMatrix(&spd_vec, &mtx_rot);
                func_8008D8EC(&pP_ptr->Workm, &mtx_rot);

                scaCheckCollision((VECTOR*)pP_ptr->Workm.t, 200, SCA_ESP, SCA_GROUND_OM);

                if (Ground_in_flg)
                {
                    BowParts->R_0 = 2;
                    return;
                }

                add_flg = 0;

            case 1:
                spd_vec.vx = 0;
                spd_vec.vy = 800;
                spd_vec.vz = 0;
                ApplyMatrix(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                pP_ptr->Workm.t[0] += dpos_vec.vx;
                pP_ptr->Workm.t[1] += dpos_vec.vy;
                pP_ptr->Workm.t[2] += dpos_vec.vz;

                if (!add_flg)
                {
                    pP_ptr->Workm.t[0] -= dpos_vec.vx;
                    pP_ptr->Workm.t[1] -= dpos_vec.vy;
                    pP_ptr->Workm.t[2] -= dpos_vec.vz;
                }

                dirToRotation(&dpos_vec, &ang_cur);

                BowParts->Dir_y = ang_cur.vy;

                if (!pP_ptr->Pos_z)
                {
                    pTgt = findNearestActorInCone((VECTOR*)pP_ptr->Workm.t, ang_cur.vy, 10000, 800);
                }
                else
                {
                    pTgt = findNearestActorInCone((VECTOR*)pP_ptr->Workm.t, ang_cur.vy, 5000, 800);
                }

                rng_no = (USHORT)findBowHitPart(pTgt, &pP_ptr->Workm, Pl_bow_hit_parts);

                pP_tgt = pTgt->pSin_parts_ptr + rng_no;
                dir_vec.vx = (pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0]) >> 3;
                dir_vec.vy = (pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1]) >> 3;
                dir_vec.vz = (pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2]) >> 3;
                dirToRotation(&dir_vec, &ang_tgt);

                if (pTgt != pEm && pP_ptr->Timer0)
                {
                    checkAngleDiff(ang_tgt.vy, ang_cur.vy, 32, &goto_out);
                    ang_cur.vy = goto_out;
                    checkAngleDiff(ang_tgt.vz, ang_cur.vz, 88, &goto_out);
                    ang_cur.vz = goto_out;
                    RotMatrix(&ang_cur, &pP_ptr->Workm);

                    pP_ptr->Timer0 -= 1;
                }

                scaCheckCollision((VECTOR*)pP_ptr->Workm.t, 100, SCA_ESP, SCA_GROUND_OM);

                if (Ground_in_flg)
                {
                    BowParts->R_0 = 2;
                }

                if (pP_ptr->Workm.t[1] < Ceiling)
                {
                    BowParts->R_0 = 2;
                }

                if (pP_ptr->Workm.t[0] < -30000 || pP_ptr->Workm.t[0] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }
                if (pP_ptr->Workm.t[1] < -30000 || pP_ptr->Workm.t[1] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }
                if (pP_ptr->Workm.t[2] < -30000 || pP_ptr->Workm.t[2] > 30000)
                {
                    BowParts->R_0 = 2;
                    pP_ptr->Timer1 = 1;
                }

                BowParts->pAe = (ENEMY_WORK*)CheckEnemyWeaponHit((VECTOR*)pP_ptr->Workm.t, pP_ptr->Rot_y, &atk_wk, ITEM_12);

                if (BowParts->pAe)
                {
                    rng_no = findBowHitPart(BowParts->pAe, &pP_ptr->Workm, Pl_bow_hit_parts);
                    rng_no &= 0xFFFF;
                }

                water_h = getGroundHeight(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2]);
                if (water_h)
                {
                    if (water_h < pP_ptr->Workm.t[1])
                    {
                        // ang_cur.vy is re-read and narrowed as (SHORT)((USHORT)ang_cur.vy + 0x800) for each call;
                        // randByte() is declared int in this object, so its result is not masked
                        EspCall(0x1A, 0, 0, randByte() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, 0);

                        spd_vec.vy = 200;
                        EspCall(0x1A, 0, 0, randByte() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);

                        spd_vec.vy = 400;
                        EspCall(0x1A, 0, 0, randByte() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);

                        spd_vec.vy = 600;
                        EspCall(0x1A, 0, 0, randByte() * 2 + 0x418, (SHORT)((USHORT)ang_cur.vy + ANGLE_180), &pP_ptr->Workm, &spd_vec);
                    }

                    // PARTS_W.Timer2 is plain CHAR (unsigned), so a signed read needs the SCHAR lvalue form
                    if (!*(SCHAR*)&pP_ptr->Timer2 && water_h < pP_ptr->Workm.t[1])
                    {
                        pP_ptr->Timer2 = 1;
                        spd_vec.vx = pP_ptr->Workm.t[0];
                        spd_vec.vy = water_h;
                        spd_vec.vz = pP_ptr->Workm.t[2];
                        EspCall(0x1A, 5, 0, randByte() * 2 + 0x418, 0, &GsIDMATRIX, &spd_vec);
                    }
                }

                if (BowParts->pAe)
                {
                    BowParts->R_0 = 5;
                    BowParts->Hit_no = rng_no;

                    BowParts->pAe->pDamage_work = pP_ptr;
                    if (BowParts->pAe->Id == EMD_21)
                    {
                        BowParts->pAe->Spd_x = dpos_vec.vx;
                        BowParts->pAe->Spd_y = dpos_vec.vy;
                        BowParts->pAe->Spd_z = dpos_vec.vz;
                    }
                }

                break;

            case 2:
                pP_ptr->Be_flg &= ~PARTS_BE_SCALE_SIZE;
                pP_ptr[1].Be_flg &= ~PARTS_BE_SCALE_SIZE;

                if (!pP_ptr->Timer1)
                {
                    SoundEffect(SE_BANK_ARMS, 0x0A, SE_3D, (VECTOR*)pP_ptr->Workm.t);
                }

                pP_ptr->Timer0 = 20;
                BowParts->R_0 = 3;

                pP_ptr[1].Be_flg = 0;

                pP_ptr->Timer3 = pP_ptr->Workm.t[1];
                // Timer1 nonzero (left the +/-30000 bounds) muted the sound above; from here it is the
                // wobble sign, flipped every frame
                pP_ptr->Timer1 = -1;

                spd_vec.vx = 0;
                spd_vec.vy = 400;
                spd_vec.vz = 0;
                ApplyMatrix(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                spd_vec.vx = pP_ptr->Workm.t[0] += dpos_vec.vx;
                spd_vec.vy = pP_ptr->Workm.t[1] += dpos_vec.vy;
                spd_vec.vz = pP_ptr->Workm.t[2] += dpos_vec.vz;

            case 3:
                spd_vec.vx = 0;
                spd_vec.vy = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
                spd_vec.vz = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
                RotMatrix(&spd_vec, &mtx_rot);
                mulMatrix(&pP_ptr->Workm, &mtx_rot, &pP_ptr->Workm);
                pP_ptr->Timer1 *= -1;

                if ((USHORT)pP_ptr->Timer0-- == 0)
                {
                    BowParts->R_0 = 4;
                }

                if (*(INT*)&G.SaveData.Stage_no == GetStageRoom(STAGE_5, ROOM_509))
                {
                    if (!checkPointInRectXZ((VECTOR*)pP_ptr->Workm.t, Bow_Room509))
                    {
                        pP_ptr->Workm.t[1] -= 180;
                    }
                }

                break;

            case 4:
                pP_ptr->Be_flg = 0;
                pP_ptr[1].Be_flg = 0;
                BowParts->R_0 = 0xFF;

                pO = pEm->pSin_parts_ptr + 0xB;
                pP_ptr->pSuper = (ULONG*)&pO->Workm;
                pP_ptr->pOya_parts = (ULONG*)pO;
                pP_ptr->Be_flg |= PARTS_BE_KEEP_WORKM;
                pP_ptr->Pos_x = 200;
                pP_ptr->Pos_y = 912;
                pP_ptr->Pos_z = 0;

                break;

            case 5:
                pP_ptr->Be_flg &= ~PARTS_BE_SCALE_SIZE;
                pP_ptr->Timer0 = 75;
                pP_ptr[1].Be_flg &= ~PARTS_BE_SCALE_SIZE;
                if (BowParts->pAe->Id == EMD_36 || BowParts->pAe->Id == EMD_23)
                {
                    pP_ptr->Timer0 = 10;
                }
                if (BowParts->pAe->Id == EMD_26)
                {
                    pP_ptr->Timer0 = 0;
                }
                BowParts->R_0 = 6;

                pP_ptr->Timer3 = pP_ptr->Workm.t[1];
                pP_ptr->Timer1 = -1;

                pP_tgt = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                dir_vec.vx = pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0];
                dir_vec.vy = pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1];
                dir_vec.vz = pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2];
                dirToRotation(&dir_vec, &ang_tgt);
                RotMatrix(&ang_tgt, &pP_ptr->Workm);

                rng_no = isqrt(dir_vec.vx * dir_vec.vx + dir_vec.vz * dir_vec.vz);
                rng_no = isqrt(rng_no * rng_no + dir_vec.vy * dir_vec.vy);

                spd_vec.vx = 0;
                spd_vec.vy = (rng_no >> 2) * 3;
                spd_vec.vz = 0;
                ApplyMatrix(&pP_ptr->Workm, &spd_vec, &dpos_vec);
                pP_ptr->Workm.t[0] += dpos_vec.vx;
                pP_ptr->Workm.t[1] += dpos_vec.vy;
                pP_ptr->Workm.t[2] += dpos_vec.vz;

                SoundEffect(SE_BANK_ARMS, 0x0F, SE_3D, (VECTOR*)pP_ptr->Workm.t);

                pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                calcRelativeMatrix(&pO->Workm, &pP_ptr->Workm, (MATRIX*)pP_ptr->M);
                pP_ptr->pSuper = (ULONG*)&pO->Workm;
                pP_ptr->pOya_parts = (ULONG*)pO;
                pP_ptr->Be_flg &= ~PARTS_BE_KEEP_WORKM;
                if (!(BowParts->pAe->Be_flg & EM_BE_NO_STUCK_EFFECT))
                {
                    pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                    spd_vec.vx = pP_ptr->Pos_x;
                    spd_vec.vy = pP_ptr->Pos_y;
                    spd_vec.vz = pP_ptr->Pos_z;
                    // direction narrowed as (SHORT)((USHORT)BowParts->Dir_y - 0x800)
                    EspCallT(0x00, (BowParts->pAe->Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), 0x1BB8, (SHORT)((USHORT)BowParts->Dir_y - ANGLE_180), &pO->Workm, &spd_vec);
                }

            case 6:
                if ((USHORT)pP_ptr->Timer0-- == 0)
                {
                    BowParts->R_0 = 4;
                }

                if (!(pP_ptr->Timer0 & 3) && !(BowParts->pAe->Be_flg & EM_BE_NO_STUCK_EFFECT))
                {
                    pO = BowParts->pAe->pSin_parts_ptr + BowParts->Hit_no;
                    spd_vec.vx = pP_ptr->Pos_x;
                    spd_vec.vy = pP_ptr->Pos_y;
                    spd_vec.vz = pP_ptr->Pos_z;
                    // direction narrowed as in case 5; randByte() is int and not masked
                    EspCallT(0x00, (BowParts->pAe->Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3), (randByte() + 0x200) * 2, (SHORT)((USHORT)BowParts->Dir_y - ANGLE_180), &pO->Workm, &spd_vec);
                }
            }
        }
        pP_ptr++;
        pP_ptr++;
        do
        {
        } while (0);
    } while (--loop_cnt);
}
