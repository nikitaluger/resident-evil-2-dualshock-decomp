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
    ROOM_WORK* gCurrentRoom;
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

extern GLOBAL gGame;
#define G gGame
extern SCENARIO gSceneEventPtr;
#define Sce gSceneEventPtr
extern SCE_EM_SET* gSceEmSetPtr;
#define pSce_em gSceEmSetPtr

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

extern ULONG isEventFlagSet(ULONG* p, ULONG x);
#define Flg_ck isEventFlagSet
extern VOID loadEnemyOverlay(ULONG Id);
#define Em_bin_load loadEnemyOverlay
extern ULONG getEnemyType(ULONG Id);
#define Em_kind_search getEnemyType
extern ULONG loadEnemyModel(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top);
#define Emd_load loadEnemyModel
extern ULONG setPartsWork(ENEMY_WORK* pEm, ULONG Mem_top);
#define PartsWork_set setPartsWork
extern ULONG linkPartsWork(ENEMY_WORK* pEm, ULONG Mem_top, ULONG* pKan_t_ptr, ULONG Flg);
#define PartsWork_link linkPartsWork
extern VOID setSaPartsData(ENEMY_WORK* pEm, ULONG* pSa_dat);
#define Sa_dat_set setSaPartsData
extern ULONG setupPartsWork(ENEMY_WORK* pEm, ULONG Mem);
#define Mirror_model_cp setupPartsWork


#define ONE 4096
#define EM_WORK_LIMIT 0x80190000
/* sceemset GLOBAL already has pEnemy/ppEnemy_end/pFree_work/Enemy_num */
extern VOID initPartsWork(ENEMY_WORK* pEm);
#define Init_Parts_work initPartsWork
extern ULONG calcPartsWorkSize(ENEMY_WORK* pEm);
#define Mem_ck_Parts_work calcPartsWorkSize
/**
 * Clones an enemy work for the given model ID. Reuses an inactive slot of the same ID when available;
 * otherwise allocates a new ENEMY_WORK by copying model/animation state from an active same-ID source,
 * initializes parts/SA data, and returns it (or NULL on failure).
 */
ENEMY_WORK* cloneEnemyWork(UCHAR Id)
{
    LONG i;                   /* slot scan countdown from 32, becomes Work_no */
    LONG endMoved;            /* 1 when ppEnemy_end was moved up */
    ENEMY_WORK* pEm;          /* work slot being inspected/returned */
    ENEMY_WORK* pSource;      /* existing active work of the same Id to clone from */
    ENEMY_WORK** ppSlot;      /* cursor over G.pEnemy */
    ENEMY_WORK** pOldEnd;     /* ppEnemy_end before extension */
    ULONG memTop;             /* next free work address */
    GLOBAL* pG = &G;

    endMoved = 0;
    pSource = NULL;

    /* Reuse an inactive work of this Id; remember an active one as the clone source. */
    ppSlot = pG->pEnemy;
    do
    {
        pEm = *ppSlot;
        if (pEm->Id == Id)
        {
            pSource = pEm;
            if ((pEm->Be_flg & EM_BE_ENABLED) == 0)
            {
                *(UINT*)&pEm->Routine_0 = EM_R0_INIT;    /* clears Routine_0-3 */
                Init_Parts_work(pEm);
                pEm->Be_flg |= EM_BE_ENABLED;
                pG->Enemy_num++;
                return pEm;
            }
        }
        ppSlot++;
    } while (ppSlot != pG->ppEnemy_end);

    if (pSource == NULL)
        return NULL;

    /* Find the first inactive slot among the 32 slots starting at G.pEnemy[2]. */
    i = 32;
    pEm = NULL;
    ppSlot = &pG->pEnemy[2];
    do
    {
        if (((*ppSlot)->Be_flg & EM_BE_ENABLED) == 0)
        {
            pEm = *ppSlot;
            break;
        }
        ppSlot++;
    } while (--i);

    if (pEm == NULL)
        return NULL;

    if (ppSlot >= pG->ppEnemy_end)
    {
        pOldEnd = pG->ppEnemy_end;
        pG->ppEnemy_end = ppSlot + 1;
        endMoved = 1;
    }

    memTop = (ULONG)pG->pFree_work;
    *ppSlot = (ENEMY_WORK*)memTop;
    pEm = (ENEMY_WORK*)memTop;
    memTop += 0x248;

    if (memTop > EM_WORK_LIMIT - 1)
    {
        pEm->Be_flg = 0;
        if (endMoved)
        {
            pG->ppEnemy_end = pOldEnd;
        }
        return NULL;
    }

    pG->Enemy_num++;

    /* Clone model/animation pointers and state from the source enemy. */
    pEm->pSa_dat = pSource->pSa_dat;
    pEm->pSeq_t_ptr = pSource->pSeq_t_ptr;
    pEm->pKan_t_ptr = pSource->pKan_t_ptr;
    pEm->pSub0_seq_t_ptr = pSource->pSub0_seq_t_ptr;
    pEm->pSub0_kan_t_ptr = pSource->pSub0_kan_t_ptr;
    pEm->pSub1_seq_t_ptr = pSource->pSub1_seq_t_ptr;
    pEm->pSub1_kan_t_ptr = pSource->pSub1_kan_t_ptr;
    pEm->pRoom_seq_t_ptr = pSource->pRoom_seq_t_ptr;
    pEm->pRoom_kan_t_ptr = pSource->pRoom_kan_t_ptr;
    pEm->pTmd = pSource->pTmd;
    pEm->Poly_rgb = 0x808080;
    pEm->Model_type = pSource->Model_type;
    pEm->Clut = pSource->Clut;
    pEm->Tpage = pSource->Tpage;
    pEm->pTmd2 = pEm->pTmd + 7;
    pEm->Id = pSource->Id;
    pEm->Type = pSource->Type;
    pEm->nFloor = pSource->nFloor;
    pEm->Ground = pSource->Ground;
    pEm->pTbefore_func = pSource->pTbefore_func;
    pEm->pTafter_func = pSource->pTafter_func;
    pEm->Sc_id = pSource->Sc_id;
    pEm->Atd[0] = pSource->Atd[0];
    pEm->Atd[1] = pSource->Atd[1];
    pEm->Atd[2] = pSource->Atd[2];
    pEm->Super_matrix = pSource->Super_matrix;
    pEm->Super_vector = pSource->Super_vector;
    pEm->pSuper = pSource->pSuper;
    pEm->Old_x = pSource->Old_x;
    pEm->Old_y = pSource->Old_y;
    pEm->Old_z = pSource->Old_z;
    pEm->Size = pSource->Size;
    pEm->Em_set_flg = pSource->Em_set_flg;
    pEm->nOba = pSource->nOba;
    pEm->Pos_x = pSource->Pos_x;
    pEm->Pos_y = pSource->Pos_y;
    pEm->Pos_z = pSource->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = 0;
    pEm->Cdir_z = 0;

    /* Identity matrix, stored as five words. */
    *(UINT*)&pEm->M[0][0] = ONE;
    *(UINT*)&pEm->M[0][2] = 0;
    *(UINT*)&pEm->M[1][1] = ONE;
    *(UINT*)&pEm->M[2][0] = 0;
    *(UINT*)&pEm->M[2][2] = ONE;
    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Work_no = (UCHAR)i;

    *(UINT*)&pEm->Routine_0 = EM_R0_INIT;    /* clears Routine_0-3 */
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Spl_flg = 0;
    pEm->Parts0_pos_y = 4096;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Timer0 = 0;
    pEm->Timer1 = 0;
    pEm->Root_ck_cnt = pG->Enemy_num & 7;
    pEm->pTbefore_func = NULL;
    pEm->pTafter_func = NULL;
    pEm->pOn_om = NULL;

    /* The parts work follows the enemy work. */
    memTop = PartsWork_set(pEm, memTop);
    if (memTop > EM_WORK_LIMIT - 1 || memTop + Mem_ck_Parts_work(pSource) > EM_WORK_LIMIT - 1)
    {
        /* Out of memory: undo allocation. */
        pEm->Be_flg = 0;
        if (endMoved)
        {
            pG->ppEnemy_end = pOldEnd;
        }
        pG->Enemy_num--;
        return NULL;
    }

    memTop = PartsWork_link(pEm, memTop, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (UCHAR*)memTop;
    return pEm;
}
