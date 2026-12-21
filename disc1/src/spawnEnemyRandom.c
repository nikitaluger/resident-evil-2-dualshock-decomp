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
    SHORT Room_no;
    UCHAR pad1[0x294 - 0x238];
    ULONG Enemy_flg[8];
    ULONG Enemy_flg2[8];
    UCHAR pad2[0x324 - 0x2D4];
    ULONG Map_flg[5];
    UCHAR pad3[0x5D0 - 0x338];
    ULONG Ex_enemy_flg[8];
    ULONG Ex_enemy_flg2[8];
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


extern INT getRoomId(INT Stage_no, INT Room_no);
#define Stage_room_to_mapno getRoomId
extern VOID setFlagBit(ULONG* p, ULONG x);
#define Flg_on setFlagBit
extern INT Rnd(VOID);
#define Rnd Rnd

/**
 * Spawns an enemy from an SCE_EM_SET script command, with a random-chance gate on first room entry.
 * If the room's map flag is not set, it rolls against Rnd_flg and marks the spawn bit in either the
 * normal or extra enemy-flag table; it then allocates/initialises the ENEMY_WORK (reusing cached model
 * pointers when the same model is already loaded) and advances the script past the command.
 */
ULONG spawnEnemyRandom(SCE_TASK* pSce)
{
    GLOBAL* pG = &G;
    ULONG* pEnemyFlags;    /* Enemy_flg or Enemy_flg2, for the spawn check */
    ULONG* pExEnemyFlags;  /* Ex_enemy_flg or Ex_enemy_flg2 */
    ULONG* pTargetFlags;   /* array that receives the Flg_on */
    ULONG mapNo;
    UCHAR rndChance;       /* percent threshold (Rnd_flg) */
    UCHAR emSetFlgBit;     /* Em_set_flg bit to set */
    LONG rndRoll;          /* Rnd() * 100; shifted right 8 gives 0..99 */

    pSce_em = (SCE_EM_SET*)pSce->Data;
    /* written as in Sce_em_set: if / else if / else with duplicated bodies and direct G accesses,
       not one ORed condition through pG */
    if (G.SaveData.Stage_no >= STAGE_4)
    {
        pEnemyFlags = G.SaveData.Enemy_flg2;
        pExEnemyFlags = G.SaveData.Ex_enemy_flg2;
    }
    else if (StatFlag(STAT_4TH_SURVIVOR))
    {
        pEnemyFlags = G.SaveData.Enemy_flg2;
        pExEnemyFlags = G.SaveData.Ex_enemy_flg2;
    }
    else
    {
        pEnemyFlags = G.SaveData.Enemy_flg;
        pExEnemyFlags = G.SaveData.Ex_enemy_flg;
    }
    mapNo = Stage_room_to_mapno(pG->SaveData.Stage_no, pG->SaveData.Room_no);
    if (Flg_ck(pG->SaveData.Map_flg, mapNo) == 0)
    {
        rndChance = pSce_em->Rnd_flg;
        rndRoll = Rnd() * 100;
        if (rndRoll < 0)
        {
            rndRoll += 255;
        }
        /* a roll below rndChance sets the bit in pExEnemyFlags, otherwise in pEnemyFlags (which blocks the spawn below);
           each branch reloads Em_set_flg and both reach one Flg_on call */
        pTargetFlags = pExEnemyFlags;
        if ((ULONG)(rndRoll >> 8) < (ULONG)rndChance)
        {
            emSetFlgBit = pSce_em->Em_set_flg;
        }
        else
        {
            do { emSetFlgBit = pSce_em->Em_set_flg; } while (0);
            pTargetFlags = pEnemyFlags;
        }
        Flg_on(pTargetFlags, emSetFlgBit);
    }
    if ((pSce_em->Em_set_flg == EM_SET_FLG_NONE) || (Flg_ck(pEnemyFlags, pSce_em->Em_set_flg) == 0))
    {
        {
            UCHAR* pNext;         /* free-work cursor */
            INT emSlot;           /* G.pEnemy index: Em_no + 2 */
            UCHAR emId;           /* enemy Id, selects Sc_id */
            UCHAR soundFlg;
            ULONG kind;           /* Em_kind_search result, then PartsWork_set result */
            ENEMY_WORK* pEm;
            ENEMY_WORK* pPrevEm;  /* work of the previous spawn */
            SCE_EM_SET* pEmSet;

            Em_bin_load(pSce_em->Id);
            emSlot = pSce_em->Em_no + 2; /* slot 1 (the sub-player) is not counted in Enemy_num */
            if (emSlot != 1)
            {
                pG->Enemy_num++;
            }
            pEm = pG->pEnemy[emSlot] = (ENEMY_WORK*)pG->pFree_work;
            pEm->Work_no = emSlot;
            pG->pFree_work += sizeof(ENEMY_WORK);
            if (pG->ppEnemy_end < &pG->pEnemy[emSlot + 1])
            {
                pG->ppEnemy_end = &pG->pEnemy[emSlot + 1];
            }
            do { do { pNext = pG->pFree_work; } while (0); } while (0);
            pEmSet = pSce_em; /* loaded before the Be_flg store, which fills the load delay slot */
            pEm->Be_flg = EM_BE_ENABLED;
            pEm->Se_type = pEmSet->Sound_flg;

            /* same Se_tmp0 / Se_tmp1 bookkeeping as Sce_em_set */
            soundFlg = pSce_em->Sound_flg;
            if (Sce.Se_tmp0 != soundFlg)
            {
                if (Sce.Se_tmp0 != 0)
                {
                    Sce.Se_tmp1 = soundFlg;
                }
                else
                {
                    Sce.Se_tmp0 = soundFlg;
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
            pEm->Ground = pSce_em->nFloor * -1800;
            emId = pEm->Id;

            *(ULONG*)&pEm->Routine_0 = EM_R0_INIT; /* clears the four Routine bytes as one word */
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

            pEm->Sc_id = (emId < EMD_40) ? PL_SC_ID_EM : PL_SC_ID_PL;
            pEm->nOba = 0;
            pEm->Atd[0].Ofs_x = 0;
            pEm->Atd[0].Ofs_y = -1530;
            pEm->Atd[0].Ofs_z = 0;
            pEm->Atd[0].At_w = 0x1C2;
            pEm->Atd[0].At_h = 0x5FA;
            pEm->Atd[0].At_d = 0x1C2;
            pEm->Atd[0].W = 0x1C2;
            pEm->Atd[0].D = 0x1C2;
            pEm->Root_ck_cnt = emSlot & 7;

            if (pEm->Id != Sce.C_id)
            {
                Sce.C_id = pEm->Id;
                Sce.C_model_type = pEm->Model_type;
                pPrevEm = Sce.pC_em;
                Sce.pC_em = pEm;
                kind = Em_kind_search(pEm->Id);
                if (kind != Sce.C_kind)
                {
                    pEm->Model_type &= ~MODEL_TYPE_SHARE_SUB_ANIM; /* cleared when the kind differs from the previous spawn */
                }
                Sce.C_kind = (UCHAR)kind;
                pNext = (UCHAR*)Emd_load(Sce.C_id, pEm, (ULONG)pNext);
                Sce.Type = 0;
                Sce.pCScd = (UCHAR*)G.gCurrentRoom->pScd;
                if ((pEm->Model_type & MODEL_TYPE_SHARE_SUB_ANIM) != 0) /* take the sub-table pointers from the previous model */
                {
                    pEm->pSub0_kan_t_ptr = pPrevEm->pSub0_kan_t_ptr;
                    pEm->pSub0_seq_t_ptr = pPrevEm->pSub0_seq_t_ptr;
                    pEm->pSub1_kan_t_ptr = pPrevEm->pSub1_kan_t_ptr;
                    pEm->pSub1_seq_t_ptr = pPrevEm->pSub1_seq_t_ptr;
                }
            }
            else
            {
                /* same model as the previous spawn: reuse its pointers */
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
            kind = PartsWork_set(pEm, (ULONG)pNext);
            pNext = (UCHAR*)PartsWork_link(pEm, kind, pEm->pKan_t_ptr, 0);
            Sa_dat_set(pEm, pEm->pSa_dat);
            pG->pFree_work = pNext;
            if (StatFlag(STAT_MIRROR_MATRIX))
            {
                pG->pFree_work = (UCHAR*)Mirror_model_cp(pEm, (ULONG)pNext);
            }
            pEm->Move_no = 0;
            pEm->Timer0 = pSce_em->Motion;
            pEm->Timer1 = pSce_em->Ctr_flg;
            if ((pEm->Type & EM_TYPE_SCE_FLG) != 0) /* neck starts with yaw locked, pitch frozen, script speed */
            {
                pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
            }
        }
    }
    pSce->Data += sizeof(SCE_EM_SET);
    return SCE_RET_NEXT;
}
