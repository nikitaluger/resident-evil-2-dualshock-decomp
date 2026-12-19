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
    SHORT Cdir_x;        // current rotation x, fed to func_8008E1AC
    SHORT Cdir_y;        // current rotation y, fed to func_8008E1AC
    SHORT Cdir_z;        // current rotation z, fed to func_8008E1AC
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
extern GLOBAL D_800CC1A0;
#define G D_800CC1A0
#define ONE 0x1000
#define SEQ_KEY_MASK 0x00000FFF
#define JOINT_LATE_RATE 0xFFFF
#define gte_LoadAverage12(dst, src, w1, w2, out) { \
    gte_lddp(w1); gte_ldlvl(dst); gte_gpf12(); \
    gte_lddp(w2); gte_ldlvl(src); gte_gpl12(); \
    gte_stlvl(out); \
}
VOID func_8008E1AC(SVECTOR* v, MATRIX* m);
VOID func_8008D070(MATRIX* src, MATRIX* dst);
VOID gteLerpMatrixRot(MATRIX* m0, MATRIX* m1, MATRIX* dst, ULONG late);
#define KAN_XY0(a)          (((a) & 0xFFF) | (((a) & 0xFFF000) << 4))         // KAN_XYn / KAN_Zn: rotation X|Y (one word) and Z of part n of a group of 8 parts in 9 packed words
#define KAN_XY1(a)          ((((a) & 0xFFF0) >> 4) | ((a) & 0xFFF0000))
#define KAN_XY2(a)          ((((a) & 0xFFF00) >> 8) | (((a) & 0xFFF00000) >> 4))
#define KAN_XY3(a, b)       ((((a) & 0xFFF000) >> 12) | ((((a) & 0xFF000000) >> 8) | (((b) & 0xF) << 24)))
#define KAN_XY4(a, b)       (((LONG)((a) & 0xFFF0000) >> 16) | ((((a) & 0xF0000000) >> 12) | (((b) & 0xFF) << 20)))
#define KAN_XY5(a, b)       (((a) >> 20) | (((b) & 0xFFF) << 16))
#define KAN_XY6(a, b, c)    (((a) >> 24) | (((b) & 0xF) << 8) | (((c) & 0xFFF0) << 12))
#define KAN_XY7(a, b, c)    (((a) >> 28) | (((b) & 0xFF) << 4) | (((c) & 0xFFF00) << 8))
#define KAN_Z0(a, b)        (((a) >> 24) | (((b) & 0xF) << 8))
#define KAN_Z1(a, b)        (((a) >> 28) | (((b) & 0xFF) << 4))
#define KAN_Z2(b)           ((b) & 0xFFF)
#define KAN_Z3(b)           (((b) & 0xFFF0) >> 4)
#define KAN_Z4(b)           (((b) & 0xFFF00) >> 8)
#define KAN_Z5(b)           (((b) & 0xFFF000) >> 12)
#define KAN_Z6(b)           (((b) & 0xFFF0000) >> 16)
#define KAN_Z7(b)           ((b) >> 20)
#define HOKAN_TURN(v, ck)   if (ck > ANGLE_360) { v += (ck & 0x8000) ? ANGLE_360 : -ANGLE_360; }  // moves the target angle v by a full turn when its biased delta ck is over half a turn away
#define PC_SAME(x)          (-(-((ULONG)(x) + 0x100UL) + 0x100UL))            // x unchanged, written as Model_color_plus needs it for code generation
#define PC_HALF(x)          ((ULONG)(-(-(x) + 0x100UL) + 0x100UL) >> 1)       // x >> 1, same reason
#define PC_WITH_I(x)        (-(-((x) + i) + i))                               // x unchanged: i added and subtracted
#define PC_MIX(v, c)        (((v) + (c)) >> 1)                                // average of two colour channels


#define PARTS_BE_NO_ROTMATRIX (1UL << 9)
#define ANGLE_MASK 0xFFF
#define ANGLE_180 2048
#define ANGLE_360 4096
#define PartsW(Addr) ((PARTS_W*)(Addr))
/**
 * Applies one frame of an enemy move's KAN keyframe data: fills the first part's position, decodes
 * every part's rotation from the packed stream, blends them from the previous Cdir when hokan
 * interpolation is active (weighted by Late_flg), rebuilds each part's matrix and advances Move_cnt.
 * Returns 1 when the move has played all its frames, 0 otherwise.
 */
ULONG func_80029614(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG* pSeq_ptr, ULONG Late_flg)
{
    ULONG* data_ptr;  // cursor through the packed keyframe data
    PARTS_W* pP_ptr1; // part being filled
    ULONG i;          // part count, kept for the later passes
    ULONG j;          // parts left in the current pass
    ULONG hokan;      // interpolation frames remaining (Hokan_flg)
    VECTOR TV0;       // previous root position, the blend source
    LONG Pos_y;       // scratch: scaled root Y, later the blend weight
    ULONG ck;         // X delta between the two rotations, biased by 2048
    ULONG ck1;        // Y delta, biased by 2048
    ULONG ck2;        // Z delta, biased by 2048
    ULONG f_num;      // frame count of the move
    ENEMY_WORK* pEm;  // enemy being animated (G.pEm)
    MATRIX M0;        // unused; reserves a stack slot
    MATRIX M1;        // unused; reserves a stack slot

    pEm = G.pEm;
    f_num = *(USHORT*)(Seq_t_ptr + pEm->Move_no * 4);

    pP_ptr1 = pEm->pSin_parts_ptr;

    data_ptr = (ULONG*)(Kan_t_ptr + ((USHORT*)Kan_t_ptr)[1]);

    data_ptr += (((ULONG*)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & SEQ_KEY_MASK);

    Pos_y = (LONG)*data_ptr >> 16;
    Pos_y *= pEm->Parts0_pos_y;
    pP_ptr1->Pos_x = (SHORT)*data_ptr;
    pP_ptr1->Pos_y = Pos_y >> 12;
    pP_ptr1->Pos_z = ((SHORT*)data_ptr)[2];
    j = ((USHORT*)Kan_t_ptr)[2];

    hokan = pEm->Hokan_flg;
    Seq_t_ptr = (ULONG)pP_ptr1; // reused as the part cursor of the later passes
    i = j;

    if (hokan)
    {
        TV0.vx = pP_ptr1->Old_x;
        TV0.vy = pP_ptr1->Old_y;
        TV0.vz = pP_ptr1->Old_z;
        Pos_y = (Late_flg & JOINT_LATE_RATE) * hokan;
        gte_LoadAverage12(&pP_ptr1->Pos_x, &TV0, ONE - Pos_y, Pos_y, &pP_ptr1->Pos_x);
    }

    pP_ptr1->Old_x = pP_ptr1->Pos_x;
    pP_ptr1->Old_y = pP_ptr1->Pos_y;
    pP_ptr1->Old_z = pP_ptr1->Pos_z;

    data_ptr += 3;

    // goto loop form: keeps the masks in the body and the first step uncopied
Rot_loop:

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY0(*data_ptr);
        pP_ptr1->Rot_z = KAN_Z0(*data_ptr, *++data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY1(*data_ptr);
        pP_ptr1->Rot_z = KAN_Z1(*data_ptr, *++data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY2(*data_ptr);
        pP_ptr1->Rot_z = KAN_Z2(*++data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY3(*data_ptr, *++data_ptr);
        pP_ptr1->Rot_z = KAN_Z3(*data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY4(*data_ptr, *++data_ptr);
        pP_ptr1->Rot_z = KAN_Z4(*data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY5(*data_ptr, *++data_ptr);
        pP_ptr1->Rot_z = KAN_Z5(*data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY6(*data_ptr, *++data_ptr, *data_ptr);
        pP_ptr1->Rot_z = KAN_Z6(*data_ptr);
        pP_ptr1++;
        if (--j == 0)
        {
            goto Rot_end;
        }

        *(LONG*)&pP_ptr1->Rot_x = KAN_XY7(*data_ptr, *++data_ptr, *data_ptr);
        pP_ptr1->Rot_z = KAN_Z7(*data_ptr);
        data_ptr++;
        pP_ptr1++;

        if (--j)
        {
            goto Rot_loop;
        }
Rot_end:

    j = i; // part count again for the matrix pass
    pP_ptr1 = PartsW(Seq_t_ptr);
    if (!hokan)
    {
    Copy_loop:
            *(LONG*)&PartsW(Seq_t_ptr)->Cdir_x = *(LONG*)&PartsW(Seq_t_ptr)->Rot_x;
            PartsW(Seq_t_ptr)->Cdir_z = PartsW(Seq_t_ptr)->Rot_z;
            Seq_t_ptr += sizeof(PARTS_W);
        if (--i)
        {
            goto Copy_loop;
        }
    }
    else
    {
        pEm->Hokan_flg--;

    Hokan_loop:
        // empty barrier: keeps the loop-top LUI out of the branch delay slot
    empty_barrier();

            *(LONG*)&PartsW(Seq_t_ptr)->Cdir_x &= 0x0FFF0FFF;
            PartsW(Seq_t_ptr)->Cdir_z &= ANGLE_MASK;

            gte_lddp(Pos_y);
            gte_ldsv(&PartsW(Seq_t_ptr)->Cdir_x);

            ck = PartsW(Seq_t_ptr)->Rot_x - PartsW(Seq_t_ptr)->Cdir_x + ANGLE_180;
            ck1 = PartsW(Seq_t_ptr)->Rot_y - PartsW(Seq_t_ptr)->Cdir_y + ANGLE_180;
            ck2 = PartsW(Seq_t_ptr)->Rot_z - PartsW(Seq_t_ptr)->Cdir_z + ANGLE_180;

            gte_gpf12_b(); // issued before the wrap fix-ups

            HOKAN_TURN(PartsW(Seq_t_ptr)->Rot_x, ck);
            HOKAN_TURN(PartsW(Seq_t_ptr)->Rot_y, ck1);
            HOKAN_TURN(PartsW(Seq_t_ptr)->Rot_z, ck2);

            gte_lddp(ONE - Pos_y);
            gte_ldsv(&PartsW(Seq_t_ptr)->Rot_x);
            ck = (ULONG)&PartsW(Seq_t_ptr)->Cdir_x; // the store address is taken before the step (ck is dead here)
            i--;
            gte_gpl12_b();
            Seq_t_ptr += sizeof(PARTS_W);
            gte_stsv(ck);
        if (i)
        {
            goto Hokan_loop;
        }
    }

    do
    {
        if (!(pP_ptr1->Be_flg & PARTS_BE_NO_ROTMATRIX))
        {
            func_8008E1AC((SVECTOR*)&pP_ptr1->Cdir_x, (MATRIX*)pP_ptr1->M);
        }
        pP_ptr1++;
    }while (--j);

    if (++pEm->Move_cnt >= f_num)
    {
        pEm->Move_cnt = 0;
        return 1;
    }

    return 0;
}
