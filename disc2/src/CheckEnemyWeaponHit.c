/* identical to func_800470C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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


typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct MODEL_WORK MODEL_WORK;

typedef struct ATTACK_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;

typedef struct ATTACK_SEQ
{
    UCHAR Tbl_no;
    UCHAR Timer;
} ATTACK_SEQ;

typedef struct ATTACK_WORK3
{
    UCHAR Status;
    UCHAR Ck_kin;
    UCHAR Ck_tyu;
    UCHAR Ck_en;
    SHORT Off0_x;
    SHORT Off0_z;
    SHORT R0_x;
    SHORT Half0_R_z;
    SHORT Off1_x;
    SHORT Off1_z;
    SHORT R1_x;
    SHORT Half1_R_z;
    SHORT Off2_x;
    SHORT Off2_z;
    SHORT R2_x;
    SHORT Half2_R_z;
} ATTACK_WORK3;

typedef struct ATTACK_WEAPON_TBL
{
    ATTACK_WORK3* At_work_top;
    ATTACK_SEQ* At_seq_top;
} ATTACK_WEAPON_TBL;

typedef struct ATTACK_WEAPON_EM
{
    ULONG Damage;
    ULONG SubDamage;
    SHORT Jyo_ue;
    SHORT Jyo_ge;
    SHORT Tyu_ue;
    SHORT Tyu_ge;
    SHORT Ge_ue;
    SHORT Ge_ge;
} ATTACK_WEAPON_EM;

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


typedef struct GLOBAL {
    UCHAR pad0[0x2148];
    ENEMY_WORK* pEm;
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad1[0x3A0B - 0x2150];
    UCHAR Enemy_num;
    UCHAR pad2[0x3C2C - 0x3A0C];
    ENEMY_WORK* pEnemy[34];
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern ATTACK_WEAPON_EM* gAttackWeaponTblById[48];
#define PLD_COUNT 0x10
#define pEnemy_damage_tbl ((ATTACK_WEAPON_EM**)gAttackWeaponTblById + PLD_COUNT)
extern UCHAR D_800A6DB4[3][9];
#define W_at_ck D_800A6DB4

#define WEP_AT(wep_no, jtg) ((((wep_no) - 1) << 16) | (jtg))
#define WEP_AT_NO_DAMAGE 0x8000
#define WEP_CK_TYU (1 << 3)
#define SetWepCkRow(row, ck) if ((ck) & WEP_CK_TYU) { row = 1; } else { row = 0; }

#define EM_BE_ENABLED (1UL << 0)
#define EM_BE_HIT_PART0 (1UL << 26)
#define EM_BE_HIT_PART1 (1UL << 27)
#define EM_BE_HIT_PART2 (1UL << 28)
#define EM_BE_HIT_PART_MASK (EM_BE_HIT_PART0 | EM_BE_HIT_PART1 | EM_BE_HIT_PART2)
#define EM_BE_HIT_PART_SHIFT 26
#define EM_TYPE_SCE_FLG (1 << 14)
#define EM_TYPE_STOP_FLG (1 << 15)
#define EM_R0_DAMAGE 2
#define EM_R0_DIE 3
#define DAMAGE_FLG_HIT_FRONT (1UL << 5)
#define DAMAGE_FLG_HIT_LEFT (1UL << 6)
#define DAMAGE_FLG_HIT_RIGHT (1UL << 7)
#define DAMAGE_FLG_FIXED_CLEAR_MASK 0xFF00U
#define DAMAGE_CNT_MASK 0x7F
#define DAMAGE_CNT_HOLD 0x80
#define ANGLE_45 512
#define ANGLE_90 1024
#define ANGLE_180 2048
#define ANGLE_360 4096
#define ANGLE_MASK 4095
#define ITEM_02 2
#define ITEM_03 3
#define ITEM_05 5
#define ITEM_06 6
#define ITEM_19 19
#define SCA_WEP 0x80
#define SCA_LINE_3D 1

extern ULONG func_80050858(VECTOR* p0, VECTOR* p1, ULONG a2, ULONG a3);
#define Sca_ck_line func_80050858
extern LONG func_80041B20(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin);
#define Set_MinMax func_80041B20
extern ULONG func_80041CE4(MODEL_WORK* p0, MODEL_WORK* p1, ATTACK_WORK* p2);
#define Attack_r_ck0 func_80041CE4
extern ULONG func_8008D2F4(ULONG x);
#define SquareRoot0 func_8008D2F4
extern LONG getDirectionAngle(LONG x0, LONG z0, LONG x1, LONG z1);
#define Direction_ck getDirectionAngle
extern INT randByte(VOID);
#define Rnd randByte


#define ITEM_12 12
#define RNO_INIT 0
#define EM_BE_HIT_PART2 (1UL << 28)
#define SetActorState(r0, r1, r2) (((r2) << 16) + ((r1) << 8) + (r0))
extern ULONG checkAttackBoxHit(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt);
#define Attack_r_ck1 checkAttackBoxHit
/**
 * Checks a player weapon attack against active enemies, applies damage and hit reaction to the
 * selected target, and returns the hit enemy pointer (or 0 if none).
 */
ULONG CheckEnemyWeaponHit(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no)
{
    GLOBAL* pG = &G;
    ENEMY_WORK** ppTgt;         // cursor over G.pEnemy, from slot 2 to G.ppEnemy_end
    ULONG dmg_lv;               // damage level, W_no bits 28-31
    ENEMY_WORK* pHit = 0;       // target hit: the first in slot order, or the latest with W_no bit 16
    ENEMY_WORK* pTgt;           // target being tested
    ULONG Ck;                   // offset of pP into the target's padded height span
    LONG ang_dif;               // half the target's Ofs_y, then hit direction minus its facing
    ATTACK_WEAPON_EM* pAwe;     // damage table row of the hit target

    if (G.Enemy_num)
    {
        dmg_lv = W_no >> 0x1C;
        ppTgt = &pG->pEnemy[2];
        do
        {
            pTgt = *ppTgt;
            // four separate skip tests
            if (!(pTgt->Be_flg & EM_BE_ENABLED))
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Damage_cnt)
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Life < 0)
            {
                ppTgt++;
                continue;
            }
            if (pTgt->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG))
            {
                ppTgt++;
                continue;
            }
            pTgt->Damage_flg &= DAMAGE_FLG_FIXED_CLEAR_MASK;
            Ck = pTgt->Pos_y + pTgt->Atd[0].Ofs_y + (100 + pTgt->Atd[0].At_h) - pP->vy;
            if (Ck < (pTgt->Atd[0].At_h + 100) * 2)
            {
                pAtw->Half_R_z += pTgt->Eff_at_r >> 2;
                pAtw->R_x += pTgt->Eff_at_r >> 2;
                if (Attack_r_ck1(pP, Cdir_y, (VECTOR*)pTgt->Atd, pAtw))
                {
                    pTgt->Damage_flg |= 1;
                    pHit = pTgt;
                    if (W_no & 0x10000)
                    {
                        pAwe = pEnemy_damage_tbl[pHit->Id - PLD_COUNT];
                        pAwe += (W_no & 0xFFFF) - 1;
                        pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3FF;
                        if (*(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DAMAGE, ITEM_12, RNO_INIT)))
                        {
                            pHit->Tmp_routine = *(LONG*)&pHit->Routine_0;
                        }
                        *(LONG*)&pHit->Routine_0 = EM_R0_DAMAGE;
                        if (pHit->Life < 0)
                        {
                            *(LONG*)&pHit->Routine_0 = EM_R0_DIE;
                        }
                        pHit->Damage_no = 1;
                        if (W_no & 0x20000)
                        {
                            ang_dif = pHit->Atd[0].Ofs_y >> 1;
                            if (pHit->Pos_y + ang_dif < pP->vy)
                            {
                                pHit->Damage_no = 0;
                            }
                            if (pHit->Be_flg & EM_BE_HIT_PART2)
                            {
                                if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
                                {
                                    pHit->Damage_no = 2;
                                }
                            }
                        }
                        pHit->Damage_no += dmg_lv * 3;
                        pHit->Routine_1 = W_no;
                        pHit->Damage_cnt &= DAMAGE_CNT_HOLD;
                        pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & DAMAGE_CNT_MASK;
                        ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
                        ang_dif -= pHit->Cdir_y;
                        if (((ang_dif + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
                        }
                        if (((ang_dif + (ANGLE_90 + ANGLE_45)) & ANGLE_MASK) < ANGLE_90)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
                        }
                        if (((ang_dif - ANGLE_45) & ANGLE_MASK) < ANGLE_90)
                        {
                            pHit->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
                        }
                        ppTgt++;
                        continue;
                    }
                    break;
                }
                else
                {
                    pAtw->Half_R_z -= pTgt->Eff_at_r >> 2;
                    pAtw->R_x -= pTgt->Eff_at_r >> 2;
                }
            }
            ppTgt++;
        } while (ppTgt != pG->ppEnemy_end);

        if (W_no & 0x10000)
            return (ULONG)pHit;

        if (pHit)
        {
            pAwe = pEnemy_damage_tbl[pHit->Id - PLD_COUNT];
            pAwe += (W_no & 0xFFFF) - 1;
            pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3FF;
            if (*(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DAMAGE, ITEM_12, RNO_INIT)) && *(LONG*)&pHit->Routine_0 != (SetActorState(EM_R0_DIE, ITEM_12, RNO_INIT)))
            {
                pHit->Tmp_routine = *(LONG*)&pHit->Routine_0;
            }
            *(LONG*)&pHit->Routine_0 = EM_R0_DAMAGE;
            if (pHit->Life < 0)
            {
                *(LONG*)&pHit->Routine_0 = EM_R0_DIE;
            }
            pHit->Damage_no = 1;
            if (W_no & 0x20000)
            {
                ang_dif = pHit->Atd[0].Ofs_y >> 1;
                if (pHit->Pos_y + ang_dif < pP->vy)
                {
                    pHit->Damage_no = 0;
                }
                if (pHit->Be_flg & EM_BE_HIT_PART2)
                {
                    if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
                    {
                        pHit->Damage_no = 2;
                    }
                }
            }
            if ((W_no & 0x40000) && pHit->nFloor == G.pEm->nFloor)
            {
                pHit->Damage_no = 0;
            }
            pHit->Damage_no += dmg_lv * 3;
            pHit->Routine_1 = W_no;
            pHit->Damage_cnt &= DAMAGE_CNT_HOLD;
            pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & DAMAGE_CNT_MASK;
            ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
            ang_dif -= pHit->Cdir_y;
            if (((ang_dif + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
            }
            if (((ang_dif + (ANGLE_90 + ANGLE_45)) & ANGLE_MASK) < ANGLE_90)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
            }
            if (((ang_dif - ANGLE_45) & ANGLE_MASK) < ANGLE_90)
            {
                pHit->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
            }
            return (ULONG)pHit;
        }
    }
    return 0;
}

