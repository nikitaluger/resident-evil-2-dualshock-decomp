/* identical to func_8006316C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef void (*CODE_PTR)();
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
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
typedef struct GLOBAL
{
    UCHAR pad0[0x39F0];
    ULONG Status_flg;
    UCHAR pad1[0x3A0E - 0x39F4];
    USHORT Room_player_flg;
    UCHAR pad2[0x3C2C - 0x3A10];
    ENEMY_WORK* pEnemy[34];
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern USHORT gClimbSpeedById[];
extern USHORT gEnemyClimbTable[];
#define RNO_INIT 0
#define PL_R1_MV_STAND 0
#define PL_R1_SCE_CLIMB_WALK 22
#define PL_R2_CLIMB_DOWN 2
#define PL_MV08_TURN 1
#define PL_MV08_CLIMB_START 2
#define PL_MV08_CLIMB 3
#define PL_MV08_END 4
#define PL_HOKAN_NONE 0
#define PL_HOKAN_SHORT 3
#define PL_HOKAN_NORMAL 7
#define PL_WMOT_WALK 0
#define PLD_COUNT 0x10
#define EMD_40 0x40
#define EMD_45 0x45
#define EMD_4F 0x4F
#define DEST_WALK 4
#define DEST_RUN 5
#define ANGLE_45 512
#define EM_BE_FALLING (1UL << 2)
#define DAMAGE_CNT_HOLD 0x80
#define STAT_SUB_PLAYER (1UL << 28)
#define ROOM_PF_LOUD_STEP (1U << 2)
#define SEQ_STEP 0x00004000
#define SEQ_STEP_FOOT 0x00002000
#define SEQ_STEP_FOOT_SFT 13
#define PARTS_FOOT_R 4
#define STEP_RUN 1
#define JOINT_FWD 0
#define JOINT_LATE(dir, rate) ((rate) | ((dir) << 16))
#define SetMove(p, no, cnt, hokan) (*(ULONG*)&(p)->Move_no = (((hokan) << 16) + ((cnt) << 8) + (no)))
#define SplClimbDir(p) ((p)->Free[0])
#define StatFlag(mask) (G.Status_flg & (mask))
#define MoveFlag(pEm, mask) (*(pEm)->pNow_seq & (mask))
#define MoveStepFoot(pEm) (MoveFlag(pEm, SEQ_STEP_FOOT) >> SEQ_STEP_FOOT_SFT)
#define PartsFoot(foot) ((foot) * 3 + PARTS_FOOT_R)
#define PartsFootMv(pEm) PartsFoot(MoveStepFoot(pEm))
#define JointMove(pEm, Kan_t_ptr, Seq_t_ptr, dir, rate) advanceAnimationFrame(pEm, Kan_t_ptr, Seq_t_ptr, JOINT_LATE(dir, rate))
VOID moveActorByVelocity(ENEMY_WORK* pEm, LONG muki);
LONG advanceAnimationFrame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Late_flg);
VOID playFootstepSound(INT No, INT Lr, ENEMY_WORK* pEm);
/**
 * Updates the player ladder-climb state machine: aligns to the climb direction, advances the climb
 * animation, applies the climb speed/floor transition at the timed frame (with Sherry-specific
 * timing), then restores walk/run/stand on completion.
 */
VOID updatePlayerClimb(register ENEMY_WORK* pEm)
{
    USHORT oldCdirY;    // Cdir_y read before the damped update
    ULONG motionDone;        // JointMove result, nonzero when the motion ends
    UINT charId;          // Id; 0x45 and 0x4F select the Sherry timing

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_MV08_TURN;
        // these stores are overwritten by SetMove
        pEm->Move_no = 6;
        if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
        {
            pEm->Move_no = 7;
        }
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Move_cnt = 0;
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Spd_x = 50;
        pEm->Cdir_y = (SHORT)*(USHORT*)&SplClimbDir(pEm);
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV08_TURN:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        oldCdirY = pEm->Cdir_y;
        pEm->Cdir_y = ((oldCdirY & ANGLE_45) != 0) ? oldCdirY + ((oldCdirY >> 2) & 0xFF) : oldCdirY - ((oldCdirY >> 2) & 0xFF);
        if ((pEm->Cdir_y & 0x3E0) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_3 = PL_MV08_CLIMB_START;
            if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
            {
                pEm->Routine_3 = RNO_INIT;
                pEm->Routine_1++;
            }
        }
        return;
    case PL_MV08_CLIMB_START:
        pEm->Routine_3 = PL_MV08_CLIMB;
        pEm->Move_no = 6;
        pEm->Hokan_flg = PL_HOKAN_SHORT;
        // fall through
    case PL_MV08_CLIMB:
        if (pEm->Move_cnt == 0x11)
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        }
        charId = pEm->Id;
        if ((charId == EMD_45) || (charId == EMD_4F))
        {
            if (pEm->Move_cnt == 99)
            {
                pEm->Hokan_flg = PL_HOKAN_NONE;
                if (pEm->Id < PLD_COUNT)
                {
                    pEm->Spd_x = gClimbSpeedById[pEm->Id];
                }
                else
                {
                    pEm->Spd_x = gEnemyClimbTable[pEm->Id];
                }
                moveActorByVelocity(pEm, 0);
                pEm->Pos_y -= 1800;
                pEm->Ground -= 1800;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = (SHORT)pEm->Pos_x;
                pEm->Old_z = pEm->Sca_old_z = (SHORT)pEm->Pos_z;
                pEm->Old_y = (SHORT)pEm->Pos_y;
            }
            if (pEm->Move_cnt == 119)
            {
                pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
                pEm->Be_flg &= ~EM_BE_FALLING;
            }
        }
        else
        {
            if (pEm->Move_cnt == 0x1D)
            {
                if (pEm->Id < PLD_COUNT)
                {
                    pEm->Spd_x = gClimbSpeedById[pEm->Id];
                }
                else
                {
                    pEm->Spd_x = gEnemyClimbTable[pEm->Id];
                }
                moveActorByVelocity(pEm, 0);
                pEm->Pos_y -= 1800;
                pEm->Ground -= 1800;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = (SHORT)pEm->Pos_x;
                pEm->Old_z = pEm->Sca_old_z = (SHORT)pEm->Pos_z;
                pEm->Old_y = (SHORT)pEm->Pos_y;
            }
            if (pEm->Move_cnt == 49)
            {
                pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
                pEm->Be_flg &= ~EM_BE_FALLING;
            }
        }
        motionDone = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)motionDone;
        break;
    case PL_MV08_END:
        if (!StatFlag(STAT_SUB_PLAYER) || (pEm != G.pEnemy[1]))
        {
            UCHAR nextState;    // new Routine_1, stored again after the if/else

            if (pEm->Routine_1 == PL_R1_SCE_CLIMB_WALK)
            {
                nextState = (pEm->Routine_1 = DEST_WALK);
            }
            else
            {
                nextState = (pEm->Routine_1 = DEST_RUN);
            }
            pEm->Routine_1 = nextState;
        }
        else
        {
            pEm->Routine_1 = PL_R1_MV_STAND;
        }
        pEm->Routine_2 = RNO_INIT;
        pEm->Routine_3 = RNO_INIT;
        return;
    }
    if (MoveFlag(pEm, SEQ_STEP))
    {
        playFootstepSound(STEP_RUN, PartsFootMv(pEm), pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
    }
}
