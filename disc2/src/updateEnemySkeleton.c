/* identical to updateEnemySkeleton in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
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
    ULONG Be_flg;        // PARTS_BE_* bits; enemy overlays also use this word
    ULONG Attribute;     // model-work attribute bits, shared with Model_color_plus
    ULONG* pTmd;         // GT3 TMD_MEM header
    ULONG* pPacket;      // GT3 primitive packet buffer
    ULONG* pTmd2;        // GT4 TMD_MEM header
    ULONG* pPacket2;     // GT4 primitive packet buffer
    SHORT M[3][3];       // current-frame rotation matrix
    LONG Pos_x;          // position x, relative to the parent
    LONG Pos_y;          // position y, relative to the parent
    LONG Pos_z;          // position z, relative to the parent
    SHORT Old_x;         // root: previous position x (motion blend); detached part: velocity x (Parts_down)
    SHORT Old_y;         // root: previous position y; detached part: velocity y
    SHORT Old_z;         // root: previous position z; detached part: velocity z
    SHORT Old_x2;        // detached part: angle x of the rotation Workm is blended toward (Parts_down)
    SHORT Old_y2;        // detached part: angle y of that rotation
    SHORT Old_z2;        // detached part: angle z of that rotation
    USHORT dummy00;      // padding
    MATRIX Workm;        // working (world) transform matrix
    SHORT Cdir_x;        // current rotation x, fed to RotMatrix
    SHORT Cdir_y;        // current rotation y, fed to RotMatrix
    SHORT Cdir_z;        // current rotation z, fed to RotMatrix
    USHORT dummy01;      // padding
    ULONG Poly_rgb;      // base packet colour (default 0x808080)
    ULONG* pSuper;       // parent part's world matrix
    UCHAR Parts_no;      // part index
    SCHAR Timer1;        // detached part: fall acceleration, added to velocity y each frame (Parts_down)
    CHAR Timer2;         // detached part: rotation blend countdown, from 15 (Parts_down)
    UCHAR Sabun_flg;     // not used
    SHORT Rot_x;         // unpacked current-frame rotation x
    SHORT Rot_y;         // unpacked current-frame rotation y
    SHORT Rot_z;         // unpacked current-frame rotation z
    SHORT Sabun_cnt0;    // copied with Rot_x/y/z as one SVECTOR in MD_SUB.C
    SHORT Timer0;        // enemy scratch value; EM28.C sets it on part 9
    SHORT Timer3;        // detached part state: 0 not started, 3 and 2 bouncing, 1 no longer moving (Parts_down)
    ULONG* pSa_dat_head; // morph/blend data head (SABUN.C and several enemy overlays)
    SHORT Size_x;        // scale x
    SHORT Size_y;        // scale y
    SHORT Size_z;        // scale z
    SHORT dummy03;       // padding
    ULONG* pOya_parts;   // parent part, addressed as &parent->Be_flg
    SHORT Free[10];      // scratch, read through PartsColor, PartsNeck, PartsBomb, PartsRyu, PartsBow or an overlay struct
} PARTS_W;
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
typedef struct KAN_HEAD
{
    USHORT dummy00;
    USHORT Bone_ofs;
    USHORT Parts_cnt;
    USHORT Rec_hi;
} KAN_HEAD;
typedef struct KAN_FRAME
{
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    SHORT Unk_06;
    UINT Unk_08;
    UINT Unk_0c;
} KAN_FRAME;
typedef struct KAN_ROT_LANES
{
    UCHAR Unk_00, Unk_01, Unk_02, Unk_03;
} KAN_ROT_LANES;
typedef struct GLOBAL
{
    UCHAR pad0[0x2148];
    ENEMY_WORK* pEm;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
#define ONE 0x1000
#define SEQ_KEY_MASK 0x00000FFF
#define JOINT_LATE_RATE 0xFFFF
#define gte_LoadAverage12(dst, src, w1, w2, out) { \
    gte_lddp(w1); gte_ldlvl(dst); gte_gpf12(); \
    gte_lddp(w2); gte_ldlvl(src); gte_gpl12(); \
    gte_stlvl(out); \
}
VOID RotMatrix(SVECTOR* v, MATRIX* m);
VOID orthonormalizeMatrix(MATRIX* src, MATRIX* dst);
VOID interpolateRotationMatrix(MATRIX* m0, MATRIX* m1, MATRIX* dst, ULONG late);
/**
 * Unpacks one KAN animation frame into the enemy's skeleton parts, interpolating from the previous
 * pose while a joint blend is active, rebuilds each part matrix and advances the move counter. Returns
 * 1 when the current move has played its last frame.
 */
ULONG updateEnemySkeleton(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG TV0_old[3]; // saved Old_x/y/z
    ULONG Pk_w;       // low rotation bits carried into the root Rot_z
    ULONG Hk_flg;     // interpolation frames remaining (Hokan_flg)
    ULONG Parts_cnt;  // part count from the kan header
    ULONG Mv_frames;  // frame count of the move
    // 12-bit field masks of the packed rotation words, live across the unpack loop
    UINT Mask_fff000;
    UINT Mask_fff00;
    UINT Mask_fff0000;
    register UINT* pRot_w;   // cursor through the packed rotation words
    ENEMY_WORK* pEm;         // enemy being animated (G.pEm)
    PARTS_W* pP_ptr;         // current part; parts are 0xAC bytes apart
    register INT Parts_left; // parts left to unpack
    register INT Ipol_w;     // scratch: scaled root Y, later the blend weight
    register INT Fr_w;       // first word of the frame (root X and Y)
    UINT Cur_w;              // word read ahead of pRot_w
    UINT Unk3_w;             // top byte (Unk_03) of the packed word
    UINT Rot_xy8;            // rotation X/Y of the last part of the pass
    UINT Pk_w_ld;            // top byte (Unk_03) of the first packed word
    UINT Rot_xy;             // rotation X/Y of the root part
    MATRIX M0;               // previous rotation, the blend source
    SHORT* pRot_s;           // pointer to Rot_z of the next part (one PARTS_W is 0x56 shorts)
    MATRIX M1;               // new rotation, the blend target
    SHORT Rz_blk3;           // Rot_z of the third part of the pass
    // reserves 128 bytes of stack above M1; never read
    volatile INT Rsv[32];

    pEm = G.pEm;
    pRot_w = (UINT*)(Kan_t_ptr + ((KAN_HEAD*)Kan_t_ptr)->Bone_ofs);
    pRot_w += (*(UINT*)&((KAN_HEAD*)Kan_t_ptr)->Parts_cnt >> 0x12) * (SEQ_KEY_MASK & *pSeq_ptr);
    Fr_w = *(INT*)pRot_w;
    Ipol_w = Fr_w >> 0x10;
    Ipol_w *= (INT)pEm->Parts0_pos_y;
    pP_ptr = pEm->pSin_parts_ptr;
    Mv_frames = (UINT)*(USHORT*)((UINT)pEm->Move_no * 4 + Seq_t_ptr);
    pP_ptr->Pos_x = (SHORT)Fr_w;
    pP_ptr->Pos_y = Ipol_w >> 0xC;
    pP_ptr->Pos_z = (INT)((KAN_FRAME*)pRot_w)->Pos_z;
    Hk_flg = (UINT)pEm->Hokan_flg;
    Parts_cnt = (UINT)((KAN_HEAD*)Kan_t_ptr)->Parts_cnt;

    if (Hk_flg != 0)
    {
        Ipol_w = (Late_flg & JOINT_LATE_RATE) * Hk_flg;
        TV0_old[0] = (INT)pP_ptr->Old_x;
        TV0_old[1] = (INT)pP_ptr->Old_y;
        TV0_old[2] = (INT)pP_ptr->Old_z;
        gte_LoadAverage12((VECTOR*)&pP_ptr->Pos_x, (VECTOR*)TV0_old, ONE - Ipol_w, Ipol_w, (VECTOR*)&pP_ptr->Pos_x);
    }

    pP_ptr->Old_x = (SHORT)pP_ptr->Pos_x;
    pP_ptr->Old_y = (SHORT)pP_ptr->Pos_y;
    pP_ptr->Old_z = (SHORT)pP_ptr->Pos_z;

    // first part rotation from the KAN_FRAME Unk_0c word
    pRot_w += 3;
    Mask_fff000 = 0xFFF000;
    Mask_fff00 = 0xFFF00;
    Mask_fff0000 = 0xFFF0000;
    pRot_s = &pP_ptr[1].Rot_z;
    Rot_xy = (*pRot_w & 0xFFF) | (*pRot_w & Mask_fff000) << 4;
    *(UINT*)&pP_ptr->Rot_x = Rot_xy;
    Pk_w_ld = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
    pRot_w = pRot_w + 1;
    Pk_w = Pk_w_ld;
    pP_ptr->Rot_z = (USHORT)(Pk_w | (*pRot_w & 0xF) << 8);

    // unpacks 8 parts (9 words) per pass; pRot_s steps 0x56 shorts (one PARTS_W) per part
    Parts_left = Parts_cnt - 1;
    if (Parts_left != 0)
    {
        do
        {
            UINT Nxt_w; // word read ahead of pRot_w
            // one short-lived temporary per part
            UINT Wd1; // packed word of part 1 in this pass
            UINT Wd2; // packed word of part 2 in this pass
            UINT Wd3; // packed word of part 3 in this pass
            UINT Wd4; // packed word of part 4 in this pass
            UINT Wd5; // packed word of part 5 in this pass
            UINT Wd6; // packed word of part 6 in this pass
            UINT Wd7; // packed word of part 7 in this pass
            UINT Wd8; // packed word of part 8 in this pass
            *(UINT*)(pRot_s - 2) = (*pRot_w & 0xFFF0) >> 4 | (*pRot_w & Mask_fff0000);
            Wd1 = *pRot_w++;
            *pRot_s = (USHORT)(Wd1 >> 0x1C) | (USHORT)(UCHAR)*pRot_w << 4;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd2 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = (Wd2 & Mask_fff00) >> 8 | (Wd2 & 0xFFF00000) >> 4;
            *pRot_s = (USHORT)*pRot_w & 0xFFF;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd3 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = (Wd3 & Mask_fff000) >> 0xC | ((0xFF000000 & Wd3) >> 8 | (*pRot_w & 0xF) << 0x18);
            Rz_blk3 = (SHORT)((*pRot_w & 0xFFF0) >> 4);
            *pRot_s = Rz_blk3;
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd4 = *pRot_w++;
            Cur_w = *pRot_w;
            *(UINT*)(pRot_s - 2) = (INT)(Wd4 & Mask_fff0000) >> 0x10 | ((Wd4 & 0xF0000000) >> 0xC |
                                    (UINT)(UCHAR)Cur_w << 0x14);
            *pRot_s = (USHORT)((*pRot_w & Mask_fff00) >> 8);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd5 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = Wd5 >> 0x14 | (0xFFF & *pRot_w) << 0x10;
            *pRot_s = (SHORT)((*pRot_w & Mask_fff000) >> 0xC);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd6 = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
            ++pRot_w;
            *(UINT*)(pRot_s - 2) = Wd6 | (*pRot_w & 0xF) << 8 | (*pRot_w & 0xFFF0) << 0xC;
            *pRot_s = (USHORT)((*pRot_w & Mask_fff0000) >> 0x10);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Wd7 = *pRot_w++;
            *(UINT*)(pRot_s - 2) = Wd7 >> 0x1C | (*pRot_w & 0xFF) << 4 | (*pRot_w & Mask_fff00) << 8;
            *pRot_s = (USHORT)(*pRot_w++ >> 0x14);
            pRot_s += 0x56;
            if (--Parts_left == 0)
            {
                break;
            }
            Rot_xy8 = (*pRot_w & 0xFFF) | (*pRot_w & Mask_fff000) << 4;
            *(UINT*)(pRot_s - 2) = Rot_xy8;
            Unk3_w = (UINT)((KAN_ROT_LANES*)pRot_w)->Unk_03;
            pRot_w++;
            Wd8 = Unk3_w;
            Nxt_w = *pRot_w;
            *pRot_s = (USHORT)(Wd8 | (0xF & Nxt_w) << 8);
            Parts_left -= 1;
            pRot_s = pRot_s + 0x56;
        } while (Parts_left != 0);
    }

    if (Hk_flg == 0)
    {
        do
        {
            RotMatrix((SVECTOR*)&pP_ptr->Rot_x, (MATRIX*)pP_ptr->M);
            orthonormalizeMatrix((MATRIX*)pP_ptr->M, (MATRIX*)pP_ptr->M);
            Parts_cnt--;
            pP_ptr++;
        } while (Parts_cnt != 0);
    }
    else
    {
        LONG matWord; // temporary for the word-by-word matrix copy
        pEm->Hokan_flg -= 1;
        do
        {
            // M0 = previous rotation, copied as five words through one temporary
            matWord = ((LONG*)pP_ptr->M)[0];
            ((LONG*)&M0)[0] = matWord;
            matWord = ((LONG*)pP_ptr->M)[1];
            ((LONG*)&M0)[1] = matWord;
            matWord = ((LONG*)pP_ptr->M)[2];
            ((LONG*)&M0)[2] = matWord;
            matWord = ((LONG*)pP_ptr->M)[3];
            ((LONG*)&M0)[3] = matWord;
            matWord = ((LONG*)pP_ptr->M)[4];
            ((LONG*)&M0)[4] = matWord;
            // M1 = new rotation of the part
            RotMatrix((SVECTOR*)&pP_ptr->Rot_x, &M1);
            interpolateRotationMatrix(&M0, &M1, (MATRIX*)pP_ptr->M, 0xFFF - Ipol_w);
            pP_ptr++;
        } while (--Parts_cnt != 0);
    }

    {
        UCHAR cnt = pEm->Move_cnt + 1; // Move_cnt after the increment
        pEm->Move_cnt = cnt;
        if (Mv_frames <= cnt)
        {
            pEm->Move_cnt = 0;
            return 1;
        }
        return 0;
    }
}
