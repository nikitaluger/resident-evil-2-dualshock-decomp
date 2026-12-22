/* identical to func_80048314 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct ATTACK_WEAPON_TBL { void* At_work_top; void* At_seq_top; } ATTACK_WEAPON_TBL;
typedef struct GLOBAL {
    UCHAR pad0[0x39F0];
    ULONG Status_flg;
    UCHAR pad1[0x3A0E - 0x39F4];
    USHORT Room_player_flg;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork

extern VOID (*gItemIdActionRoutineTable[20])(ENEMY_WORK*);
extern ATTACK_WEAPON_TBL gPlWeaponAtkTbl[20][3];
extern UCHAR gPlWeaponAimParamTbl[20][3];
extern UCHAR gGunJtgIndexTable[5];
#define Gun_jtg_bit gGunJtgIndexTable

#define PL_TYPE_WEP_MASK 0x0FFF
#define PlWeapon(pPl) ((pPl)->Type & PL_TYPE_WEP_MASK)
#define PL_AIM_READY 1
#define PL_AIM3_SHOT 1
#define PL_AIM3_FOLLOW_UP 2
#define RNO_INIT 0
#define PL_HOKAN_NONE 0
#define PL_HOKAN_NORMAL 7
#define JOINT_FWD 0
#define JOINT_LATE(dir, rate) ((rate) | ((dir) << 16))
#define ROOM_PF_STATE_A (1U << 0)
#define STAT_BG_HOLD (1UL << 7)
#define KEY_RIGHT 0x0002
#define KEY_LEFT 0x0008
#define KEY_AIM_FIRE 0x0040
#define KEY_AIM 0x0100
#define WEP_AT(wep_no, jtg) ((((wep_no) - 1) << 16) | (jtg))
#define WEP_AT_NO_DAMAGE 0x8000
#define SetActorSubState(lo, hi) (((hi) << 8) + (lo))
#define SetMove(p, no, cnt, hokan) (*(ULONG*)&(p)->Move_no = (((hokan) << 16) + ((cnt) << 8) + (no)))
#define ONE 4096
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define ESP_TYPE(move, clut) (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall(ESP_BIT(id, ESP_TYPE(move, clut), mag), (LONG)(dir_y), (MATRIX*)(pmat), (SVECTOR*)(svec))
#define JointMove(pEm, Kan, Seq, dir, rate) advanceAnimationFrame(pEm, (ULONG)(Kan), (ULONG)(Seq), JOINT_LATE(dir, rate))

extern ULONG setPlayerWeaponShapeFlag(ENEMY_WORK* pEm, ATTACK_WEAPON_TBL* At_tbl_top);
#define init_Weapon_at setPlayerWeaponShapeFlag
extern ULONG processWeaponAttackHit(ENEMY_WORK* pEm, ULONG W_no, ATTACK_WEAPON_TBL* At_tbl_top);
#define Weapon_at_ck processWeaponAttackHit
extern ULONG checkItemUsable(ULONG id, ULONG flag);
#define Tama_decrease_i checkItemUsable
extern VOID padVibSet0(LONG Time, LONG Attr);
#define Pad_vib_set0 padVibSet0
extern VOID padVibSet1(LONG Time, LONG Power, LONG Attr);
#define Pad_vib_set1 padVibSet1
extern ULONG advanceAnimationFrame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Late_flg);
extern VOID startPadVibration(ENEMY_WORK* pEm);
#define Pl_weapon_vib startPadVibration
extern VOID spawnActorParticleBurst(ENEMY_WORK* pEm);
#define Pl_water spawnActorParticleBurst
extern VOID evalActorMotion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);
#define Spd_get evalActorMotion
extern VOID moveActorByVelocity(ENEMY_WORK* pEm, ULONG v);
#define Add_speedXZ moveActorByVelocity
extern UCHAR espCall(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);
#define Esp_call espCall

/**
 * Updates the player's aimed-gun shot routine: performs initial hit check/ammo use, spawns
 * muzzle/water effects, handles follow-up fire, and exits back to aim-ready when animation/input
 * conditions are met.
 */
VOID updatePlayerGunAimShot(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
    UCHAR sub_st;                     // jtg_tbl index, 2 then 1 (entry 0 is never read)
    ULONG ck_ret;                     // Weapon_at_ck and JointMove results
    INT hit_res;                      // Sce_free2 (target found by Weapon_at_ck, 0 = none), read at Move_cnt 4
    INT hit_res2;                     // Sce_free2, read at Move_cnt 1
    ATTACK_WEAPON_TBL* At_tbl_top;    // weapon table entry of the aim angle being tried
    SVECTOR esp_vec;                  // effect offset
    // the initialiser is byte-copied (lb/sb) from .rdata
    UCHAR jtg_tbl[3] = { 4, 1, 2 };    // aim angle index per sub_st
    UCHAR jtg_sel;                     // jtg_tbl[sub_st]

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_AIM3_SHOT;
        SetMove(pEm, 10, 0, PL_HOKAN_NORMAL);
        G.Room_player_flg |= ROOM_PF_STATE_A;
        gItemIdActionRoutineTable[PlWeapon(pEm)](pEm);
        sub_st = 2; // stored after the call (a local the callee cannot reach)
        do
        {
            jtg_sel = jtg_tbl[sub_st];
            At_tbl_top = &gPlWeaponAtkTbl[PlWeapon(pEm)][Gun_jtg_bit[jtg_sel]];
            init_Weapon_at(pEm, At_tbl_top);
            ck_ret = Weapon_at_ck(pEm, WEP_AT(PlWeapon(pEm), (ULONG)jtg_sel) | WEP_AT_NO_DAMAGE, At_tbl_top);
            *(ULONG*)&pEm->Sce_free2 = ck_ret;
            if (ck_ret != 0)
            {
                break;
            }
        } while (--sub_st != 0);
        Tama_decrease_i(PlWeapon(pEm), 0);
        Pad_vib_set0(3, 0);
        Pad_vib_set1(5, 150, 0);
    case PL_AIM3_SHOT:
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        }
        if ((pEm->Move_cnt == 4) && (hit_res = *(INT*)&pEm->Sce_free2, hit_res != 0))
        {
            pEm->Routine_3 = PL_AIM3_FOLLOW_UP;
            SetMove(pEm, 11, 0, PL_HOKAN_NONE);
            Tama_decrease_i(PlWeapon(pEm), 1);
            Pl_weapon_vib(pEm);
        }
        if (pEm->Move_cnt == 1)
        {
            PARTS_W* pParts;    // parts array

            pParts = pEm->pSin_parts_ptr;
            esp_vec.vx = 130;
            esp_vec.vy = 1300;
            esp_vec.vz = 0;
            EspCall(0x01, 0, 5, 0x1800, 0, &pParts[0xB].Workm, &esp_vec);
            if ((pEm->Move_cnt == 1) && (hit_res2 = *(INT*)&pEm->Sce_free2, hit_res2 == 0))
            {
                PARTS_W* pParts_b;    // parts array

                pParts_b = pEm->pSin_parts_ptr;
                esp_vec.vx = 130;
                esp_vec.vy = 1720;
                esp_vec.vz = 0;
                EspCall(0x06, 3, 0, ONE, pEm->Cdir_y, &pParts_b[0xB].Workm, &esp_vec);
            }
        }
        if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        break;
    case PL_AIM3_FOLLOW_UP:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        ck_ret = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (ck_ret != 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
        }
        Add_speedXZ(pEm, 0);
        if ((0x14 < pEm->Move_cnt) && ((Key & KEY_AIM) == 0))
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            *(UINT*)&pEm->Spd_x = 0; // Spd_x and Spd_y
            pEm->Spd_z = 0;
            return;
        }
        if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0))
        {
            Pl_water(pEm);
        }
        if (pEm->Move_cnt == 1)
        {
            PARTS_W* pParts_c;    // parts array

            pParts_c = pEm->pSin_parts_ptr;
            esp_vec.vx = 130;
            esp_vec.vy = 1720;
            esp_vec.vz = 0;
            EspCall(0x06, 2, 0, ONE, pEm->Cdir_y, &pParts_c[0xB].Workm, &esp_vec);
        }
        G.Status_flg &= ~STAT_BG_HOLD;
        break;
    }
    if ((Key & KEY_LEFT) != 0)
    {
        pEm->Cdir_y = pEm->Cdir_y + -8;
    }
    if ((Key & KEY_RIGHT) != 0)
    {
        pEm->Cdir_y += 8;
    }
    if (((Key & KEY_AIM) == 0) && ((gPlWeaponAimParamTbl[PlWeapon(pEm) - 1][0] & 0x7F) < pEm->Move_cnt))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
    return;
}

