/* identical to func_8005714C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;
typedef void (*CODE_PTR)();

typedef struct AT_DATA {
    LONG X, Y, Z;
    USHORT W, D;
    SHORT Ofs_x, Ofs_z, Ofs_y;
    USHORT At_w, At_d, At_h;
    SHORT Atw_x, Atw_z;
} AT_DATA;

typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0, Routine_1, Routine_2, Routine_3;
    UCHAR Id, Sc_id, At_obj_no, At_sce_no, Work_no, At_em_no;
    USHORT At_em_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x, Pos_y, Pos_z;
    SHORT Old_x, Old_y, Old_z, Old_x2, Old_y2, Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x, Cdir_y, Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    AT_DATA Atd[4];
    UCHAR Tpage, Clut, nFloor, Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    ULONG Sca_info;
    struct SCA_DATA* pSca_hit_data;
    SHORT Sca_old_x, Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    SHORT Spd_x, Spd_y, Spd_z;
    UCHAR In_screen, Model_Tex_type, Move_no, Move_cnt, Hokan_flg, Mplay_flg, Root_ck_cnt;
    SCHAR D_life_u, D_life_c, D_life_d;
    USHORT Status_flg;
    SHORT Life, Timer0, Timer1, Fpos_x, Fpos_y, Fpos_z, Max_life;
    SHORT Base_pos_x, Base_pos_y, Base_pos_z;
    CHAR Timer2;
    SCHAR Timer3;
    ULONG* pKage_work;
    SHORT Neck_point_x, Neck_point_y, Neck_point_z, Size;
    ULONG* pNow_seq;
    ULONG* pSeq_t_ptr;
    ULONG* pSub0_kan_t_ptr;
    ULONG* pSub0_seq_t_ptr;
    ULONG* pSub1_kan_t_ptr;
    ULONG* pSub1_seq_t_ptr;
    ULONG* pRoom_kan_t_ptr;
    ULONG* pRoom_seq_t_ptr;
    struct PARTS_W* pSin_parts_ptr;
    ULONG* pParts_tmd;
    ULONG* pParts_packet;
    ULONG* pM_char_ptr;
    ULONG* pM_option_tmd;
    ULONG* pM_option_packet;
    ULONG* pM_Kage_work;
    ULONG* pEnemy_ptr;
    ULONG* pEnemy_neck;
    ULONG* pSa_dat;
    UCHAR Neck_flg, Neck_no;
    SHORT Ground;
    SHORT Dest_x, Dest_z;
    USHORT Down_cnt;
    UCHAR At_hit_flg, Set_flg_no;
    USHORT Sce_flg;
    UCHAR Em_set_flg, Model_type;
    USHORT Damage_flg;
    UCHAR Damage_no, Damage_cnt;
    SHORT Sce_free0, Sce_free1, Sce_free2, Sce_free3;
    SHORT Spl_flg;
    SHORT Parts0_pos_y;
    struct SCA_DATA* pT_xz;
    struct OBJ_MODEL_WORK* pOn_om;
    ULONG nOba;
    UCHAR Attw_timer, Attw_seq_no;
    SHORT Eff_at_r;
    ULONG L_pl;
    ULONG L_spl;
    SHORT Dir_spl;
    CHAR Se_type;
    UCHAR Area_no;
    ULONG Tmp_routine;
    struct PARTS_W* pDamage_work;
    CODE_PTR pTbefore_func;
    CODE_PTR pTafter_func;
    SHORT Spd_base_x, Spd_base_y, Spd_base_z, Kage_ofs;
    ULONG Free[12];
    UCHAR Stride_pad[4];
} ENEMY_WORK;

typedef struct SCE_TASK {
    UCHAR pad[0x1C];
    UCHAR* Data;
} SCE_TASK;

typedef struct SCENARIO {
    UCHAR* pCScd;
    ENEMY_WORK* pC_em;
    UCHAR pad1[0x4];
    UCHAR Type, Cut_old, C_id, C_model_type, C_kind;
    UCHAR Mizu_div_max, Mizu_div_ctr, Rbj_reset_flg;
    UCHAR Se_tmp0, Se_tmp1, Se_vol;
} SCENARIO;

typedef struct SCE_EM_SET1 {
    UCHAR Opcode, Nop;
    SCHAR Em_no;
    UCHAR Id;
    USHORT Type;
    UCHAR nFloor, Sound_flg, Model_type, Em_set_flg;
    SHORT Pos_x, Pos_y, Pos_z, Cdir_y, Motion, Ctr_flg;
} SCE_EM_SET1;

typedef struct SCE_EM_SET {
    UCHAR Opcode, Nop;
    SCHAR Em_no;
    UCHAR Id;
    USHORT Type;
    UCHAR nFloor, Sound_flg, Model_type, Em_set_flg;
    SHORT Pos_x, Pos_y, Pos_z, Cdir_y, Motion, Ctr_flg;
    UCHAR Rnd_flg, Nop1;
} SCE_EM_SET;

typedef struct ROOM_WORK {
    UCHAR pad[0x4C];
    UCHAR* pScd;
} ROOM_WORK;

typedef struct SAVE_DATA {
    UCHAR pad0[0x234];
    SHORT Stage_no;
    UCHAR pad1[0x294 - 0x236];
    ULONG Enemy_flg[8];
    ULONG Enemy_flg2[8];
} SAVE_DATA;

typedef struct GLOBAL {
    UCHAR pad0[0x213C];
    ROOM_WORK* pRoom;
    UCHAR pad1[0x2144 - 0x2140];
    UCHAR* pFree_work;
    UCHAR pad2[0x214C - 0x2148];
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad3[0x39F0 - 0x2150];
    ULONG Status_flg;
    UCHAR pad4[0x3A0B - 0x39F4];
    UCHAR Enemy_num;
    UCHAR pad5[0x3C2C - 0x3A0C];
    ENEMY_WORK* pEnemy[34];
    UCHAR pad6[0x8400 - 0x3C2C - 34 * 4];
    SAVE_DATA SaveData;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern SCENARIO gSceneCurrentTaskPtr;
#define Sce gSceneCurrentTaskPtr
extern SCE_EM_SET* D_800D5BA0;
#define pSce_em D_800D5BA0

#define STAGE_4 3
#define STAT_4TH_SURVIVOR (1UL << 25)
#define STAT_MIRROR_MATRIX (1UL << 16)
#define EM_SET_FLG_NONE 0xFF
#define EM_BE_ENABLED (1UL << 0)
#define EM_R0_INIT 0
#define DAMAGE_CNT_NONE 0
#define SCE_FLG_CLEAR 0
#define EMD_40 0x40
#define PL_SC_ID_EM 0x04
#define PL_SC_ID_PL 0x80
#define MODEL_TYPE_SHARE_SUB_ANIM 0x80
#define EM_TYPE_SCE_FLG (1 << 14)
#define NECK_FLG_LOCK_BODY_YAW (1UL << 1)
#define NECK_FLG_FREEZE_PITCH (1UL << 4)
#define NECK_FLG_SCE_SPEED (1UL << 7)
#define SCE_RET_NEXT 1
#define StatFlag(mask) (G.Status_flg & (mask))

extern ULONG checkBitFlag(ULONG* p, ULONG x);
#define Flg_ck checkBitFlag
extern VOID loadEnemyOverlay(ULONG Id);
#define Em_bin_load loadEnemyOverlay
extern ULONG func_80052ACC(ULONG Id);
#define Em_kind_search func_80052ACC
extern ULONG initEnemyModel(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top);
#define Emd_load initEnemyModel
extern ULONG setupEnemyPartsWork(ENEMY_WORK* pEm, ULONG Mem_top);
#define PartsWork_set setupEnemyPartsWork
extern ULONG linkEnemyPartsWork(ENEMY_WORK* pEm, ULONG Mem_top, ULONG* pKan_t_ptr, ULONG Flg);
#define PartsWork_link linkEnemyPartsWork
extern VOID setEnemySaData(ENEMY_WORK* pEm, ULONG* pSa_dat);
#define Sa_dat_set setEnemySaData
extern ULONG copyEnemyPartsWork(ENEMY_WORK* pEm, ULONG Mem);
#define Mirror_model_cp copyEnemyPartsWork

/**
 * Loads and initializes an enemy actor from scenario script EM_SET data, reusing model resources when
 * possible, and advances the script pointer.
 */
ULONG SetupScenarioEnemy(SCE_TASK* pSce)
{
    register GLOBAL* pG = &G;
    register LONG Em_no;     // G.pEnemy index: Em_no + 2 (slot 1 is the sub-player)
    register ULONG Mem_top;  // free-work cursor
    register ULONG Kind;
    register ENEMY_WORK* pEm;
    register ENEMY_WORK* pT; // work of the previous spawn
    register ULONG* A0;      // spawn-flag array (Enemy_flg or Enemy_flg2)

    pSce_em = (SCE_EM_SET*)pSce->Data;

    if (G.SaveData.Stage_no >= STAGE_4)
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else if (StatFlag(STAT_4TH_SURVIVOR))
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else
    {
        A0 = G.SaveData.Enemy_flg;
    }

    if (pSce_em->Em_set_flg != EM_SET_FLG_NONE && Flg_ck(A0, pSce_em->Em_set_flg))
        goto exit;

    Em_bin_load(pSce_em->Id);

    Em_no = pSce_em->Em_no + 2;

    if (Em_no != 1)
    {
        pG->Enemy_num++;
    }

    pEm = pG->pEnemy[Em_no] = (ENEMY_WORK*)pG->pFree_work;
    pEm->Work_no = Em_no;
    pG->pFree_work += sizeof(ENEMY_WORK);

    if (pG->ppEnemy_end < &pG->pEnemy[Em_no + 1])
    {
        pG->ppEnemy_end = &pG->pEnemy[Em_no + 1];
    }

    Mem_top = (ULONG)pG->pFree_work;

    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Se_type = pSce_em->Sound_flg;

    // Sound_flg values for Sce_se_set: Se_tmp0 the first nonzero one, Se_tmp1 the latest different one
    if (Sce.Se_tmp0 != pSce_em->Sound_flg)
    {
        if (Sce.Se_tmp0 != 0)
        {
            Sce.Se_tmp1 = pSce_em->Sound_flg;
        }
        else
        {
            Sce.Se_tmp0 = pSce_em->Sound_flg;
        }
    }
    pEm->Pos_x = pEm->Old_x = pSce_em->Pos_x;
    pEm->Pos_y = pEm->Old_y = pSce_em->Pos_y;
    pEm->Pos_z = pEm->Old_z = pSce_em->Pos_z;
    pEm->Sca_old_x = pSce_em->Pos_x;
    pEm->Sca_old_z = pSce_em->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = pSce_em->Cdir_y;
    pEm->Cdir_z = 0;
    pEm->Id = pSce_em->Id;
    pEm->Type = pSce_em->Type;
    pEm->Em_set_flg = pSce_em->Em_set_flg;
    pEm->Model_type = pSce_em->Model_type;
    pEm->nFloor = pSce_em->nFloor;
    pEm->Ground = -1800 * pSce_em->nFloor;
    *(ULONG*)&pEm->Routine_0 = EM_R0_INIT; // clears the four Routine bytes as one word
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Parts0_pos_y = 4096;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = 0;
    pEm->Kage_ofs = 0;
    pEm->Water = 0;
    pEm->L_pl = 0;
    pEm->L_spl = 0;

    if (pEm->Id < EMD_40)
    {
        pEm->Sc_id = PL_SC_ID_EM;
    }
    else
    {
        pEm->Sc_id = PL_SC_ID_PL;
    }

    pEm->nOba = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1530;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;

    pEm->Root_ck_cnt = Em_no & 7;

    if (pEm->Id != Sce.C_id)
    {
        Sce.C_id = pEm->Id;
        Sce.C_model_type = pEm->Model_type;
        pT = Sce.pC_em;
        Sce.pC_em = pEm;

        Kind = Em_kind_search(pEm->Id);
        if (Kind != Sce.C_kind)
        {
            pEm->Model_type &= ~MODEL_TYPE_SHARE_SUB_ANIM;
        }

        Sce.C_kind = Kind;

        Mem_top = Emd_load(Sce.C_id, pEm, Mem_top);
        Sce.Type = 0;
        Sce.pCScd = (UCHAR*)G.pRoom->pScd;

        if (pEm->Model_type & MODEL_TYPE_SHARE_SUB_ANIM)
        {
            pEm->pSub0_kan_t_ptr = pT->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = pT->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = pT->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = pT->pSub1_seq_t_ptr;
        }
    }
    else
    {
        // same model as the previous spawn: reuse its pointers
        pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
        pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
        pEm->pTmd = Sce.pC_em->pTmd;
        pEm->pTmd2 = Sce.pC_em->pTmd2;
        pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
        pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
        pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
        pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
        pEm->pSa_dat = Sce.pC_em->pSa_dat;
        pEm->Tpage = Sce.pC_em->Tpage;
        pEm->Clut = Sce.pC_em->Clut;
    }

    Mem_top = PartsWork_set(pEm, Mem_top);
    Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (UCHAR*)Mem_top;

    if (StatFlag(STAT_MIRROR_MATRIX))
    {
        pG->pFree_work = (UCHAR*)Mirror_model_cp(pEm, Mem_top);
    }

    pEm->Move_no = 0;
    pEm->Timer0 = pSce_em->Motion;
    pEm->Timer1 = pSce_em->Ctr_flg;
    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    }

exit:
    pSce->Data += sizeof(SCE_EM_SET1);
    return SCE_RET_NEXT;
}

