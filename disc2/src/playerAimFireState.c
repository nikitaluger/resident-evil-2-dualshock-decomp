/* identical to func_80043908 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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
#define ONE 4096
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
typedef struct ATTACK_WORK3 { UCHAR pad[0x18]; } ATTACK_WORK3;
typedef struct ATTACK_SEQ { UCHAR pad[2]; } ATTACK_SEQ;
typedef struct ATTACK_WEAPON_TBL
{
    ATTACK_WORK3* At_work_top;
    ATTACK_SEQ* At_seq_top;
} ATTACK_WEAPON_TBL;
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
    UCHAR pad0[0x3A0E];
    USHORT Room_player_flg;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern UCHAR gPlWeaponAimLimitTbl[19][3];
#define Pl_weapon_kyan gPlWeaponAimLimitTbl
extern ATTACK_WEAPON_TBL gPlWeaponAtkTbl[19][3];
#define Pl_weapon_tbl gPlWeaponAtkTbl
extern UCHAR gGunJtgIndexTable[];
#define Gun_jtg_bit gGunJtgIndexTable
extern VOID (*gItemIdActionRoutineTable[])(ENEMY_WORK*);
#define pl_mv05_t2_init gItemIdActionRoutineTable
extern VOID (*gItemIdAttackEffectRoutineTable[])(ENEMY_WORK*);
#define pl_mv05_t2_spr gItemIdAttackEffectRoutineTable
#define RNO_INIT 0
#define PL_AIM_RUN 1
#define PL_AIM_READY 1
#define STATUS_FLG_AIM_SHIFT 13
#define EM_BE_AIM_SHIFT 29
#define KEY_LEFT 0x0008
#define KEY_RIGHT 0x0002
#define KEY_AIM 0x0100
#define PL_HOKAN_NORMAL 7
#define ROOM_PF_STATE_A (1U << 0)
#define PL_WMOT_FIRE_DOWN 14
#define PL_WMOT_FIRE_LEVEL 10
#define PL_WMOT_FIRE_UP 12
#define ITEM_02 2
#define ITEM_06 6
#define ITEM_08 8
#define ITEM_09 9
#define ITEM_12 12
#define PLD_08 0x08
#define PLD_0A 0x0A
#define PLD_0B 0x0B
#define WEP_AT(wep_no, jtg) ((((wep_no) - 1) << 16) | (jtg))
#define PlWeapon(pPl) ((pPl)->Type & 0xFFF)
#define MOVE_WORD(no, cnt, hokan) (((hokan) << 16) + ((cnt) << 8) + (no))
#define SET_MOVE_WORD(p, word) (*(ULONG*)&(p)->Move_no = (word))
#define SetMove(p, no, cnt, hokan) SET_MOVE_WORD(p, MOVE_WORD(no, cnt, hokan))
#define SetActorSubState(lo, hi) (((hi) << 8) + (lo))
#define JOINT_FWD 0
#define JOINT_LATE(dir, rate) ((rate) | ((dir) << 16))
#define JointMove(pEm, Kan_t_ptr, Seq_t_ptr, dir, rate) Joint_move(pEm, Kan_t_ptr, Seq_t_ptr, JOINT_LATE(dir, rate))
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define ESP_TYPE(move, clut) (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) Esp_call(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
VOID SetMove_dummy(void);
VOID checkHandAim(ENEMY_WORK* pEm, LONG Ck_pos_y, SHORT Type);
VOID setPlayerWeaponShapeFlag(ENEMY_WORK* pEm, ATTACK_WEAPON_TBL* At_tbl_top);
ULONG processWeaponAttackHit(ENEMY_WORK* pEm, ULONG W_no, ATTACK_WEAPON_TBL* At_tbl_top);
VOID spawnGunFlashEffect(ENEMY_WORK* pEm, PARTS_W* pParts);
VOID startPadVibration(ENEMY_WORK* pEm);
ULONG advanceAnimationFrame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Late_flg);
VOID evalActorMotion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);
VOID spawnActorParticleBurst(ENEMY_WORK* pEm);
ULONG moveActorByVelocity(ENEMY_WORK* pEm, ULONG a1);
INT randByte(VOID);
UCHAR espCall(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);
#define Esp_call espCall
#define Joint_move advanceAnimationFrame
/**
 * Handles the player firing state while aiming: initializes the shot, spawns muzzle flash and water
 * splashes, processes aim turning and weapon hit checks, then returns to aim-ready when the animation
 * or aim input ends.
 */
VOID playerAimFireState(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    register PARTS_W* pP_ptr;    // parts array
    register USHORT Jtg_no;      // EM_BE_AIM_* field set by Hand_ck (1 below, 2 inside, 4 above), indexes Gun_jtg_bit
    ULONG randomVal;                 // random value in the EspCall id
    ULONG moveResult;                // JointMove result
    USHORT weaponType;              // PlWeapon(pEm)
    SHORT mv_tbl[5] =    // motion per Status_flg aim state
    {
        0,                  // 0 //
        PL_WMOT_FIRE_DOWN,  // 1 //
        PL_WMOT_FIRE_LEVEL, // 2 //
        0,                  // 3 //
        PL_WMOT_FIRE_UP     // 4 //
    };
    SVECTOR esp_vec;             // effect offset

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, (SHORT)mv_tbl[(UINT)(pEm->Status_flg >> STATUS_FLG_AIM_SHIFT)], 0, PL_HOKAN_NORMAL);
        G.Room_player_flg |= ROOM_PF_STATE_A;
        pl_mv05_t2_init[PlWeapon(pEm)](pEm);
        if (((pEm->Id == PLD_08) || (pEm->Id == PLD_0A)) && (PlWeapon(pEm) == ITEM_02))
        {
            checkHandAim(pEm, pEm->pSin_parts_ptr[0xB].Workm.t[1], PlWeapon(pEm));
        }
        else
        {
            checkHandAim(pEm, pEm->pSin_parts_ptr[0xE].Workm.t[1], PlWeapon(pEm));
        }
        setPlayerWeaponShapeFlag(pEm, &Pl_weapon_tbl[PlWeapon(pEm)][Gun_jtg_bit[pEm->Be_flg >> EM_BE_AIM_SHIFT]]);
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
        spawnGunFlashEffect(pEm, pEm->pSin_parts_ptr + 0xB);
        startPadVibration(pEm);
    }
    if (PlWeapon(pEm) < ITEM_09 || PlWeapon(pEm) > ITEM_12)
    {
        Jtg_no = pEm->Be_flg >> EM_BE_AIM_SHIFT;
        processWeaponAttackHit(pEm, WEP_AT(PlWeapon(pEm), Jtg_no), &Pl_weapon_tbl[PlWeapon(pEm)][Gun_jtg_bit[Jtg_no]]);
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + 8;
    }
    if (((Key & KEY_AIM) == 0) && ((Pl_weapon_kyan[PlWeapon(pEm) - 1][2] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
        pEm->Spd_z = 0;
    }
    else
    {
        weaponType = PlWeapon(pEm);
        if (((weaponType == ITEM_08) || (weaponType == ITEM_06)) && (pEm->Id != PLD_0B))
        {
            evalActorMotion(pEm, Kan, Seq, JOINT_FWD);
        }
        moveResult = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (moveResult != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        if (pEm->Water != 0)
        {
            if (((pEm->Water < pEm->Ground) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
            {
                spawnActorParticleBurst(pEm);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vx = 0;
            esp_vec.vy = 300;
            esp_vec.vz = 0;
            if ((INT)pEm->Water < pP_ptr[0xB].Workm.t[1] + 300)
            {
                randomVal = randByte();
                EspCall(0x1A, 0, 0, ((UINT)randomVal) * 4 + 0x60CU, pEm->Cdir_y, &pP_ptr[0xB].Workm, &esp_vec);
            }
            pP_ptr = pEm->pSin_parts_ptr;
            if ((INT)pEm->Water < pP_ptr[0xE].Workm.t[1] + 200)
            {
                randomVal = randByte();
                EspCall(0x1A, 0, 0, ((UINT)randomVal) * 4 + 0x60CU, pEm->Cdir_y, &pP_ptr[0xE].Workm, &esp_vec);
            }
        }
        moveActorByVelocity(pEm, 0);
        pl_mv05_t2_spr[PlWeapon(pEm)](pEm);
    }
}
