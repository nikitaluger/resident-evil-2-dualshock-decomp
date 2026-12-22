/* identical to func_800410CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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


typedef struct GLOBAL_WEP {
    UCHAR pad0[0x214C];
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad1[0x3A0B - 0x2150];
    UCHAR Enemy_num;
    UCHAR pad2[0x3C2C - 0x3A0C];
    ENEMY_WORK* pEnemy[34];
} GLOBAL_WEP;

extern GLOBAL_WEP gGpuWork;
#define G gGpuWork
extern ATTACK_WEAPON_EM* gAttackWeaponTblById[48];
#define PLD_COUNT 0x10
#define pEnemy_damage_tbl ((ATTACK_WEAPON_EM**)gAttackWeaponTblById + PLD_COUNT)
extern UCHAR D_800A6D70[3][9];
#define W_at_ck D_800A6D70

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

extern ULONG scaCheckLine(VECTOR* p0, VECTOR* p1, ULONG a2, ULONG a3);
#define Sca_ck_line scaCheckLine
extern LONG calcAttackDamageRange(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin);
#define Set_MinMax calcAttackDamageRange
extern ULONG checkWeaponHit(MODEL_WORK* p0, MODEL_WORK* p1, ATTACK_WORK* p2);
#define Attack_r_ck0 checkWeaponHit
extern ULONG isqrt(ULONG x);
#define SquareRoot0 isqrt
extern LONG getDirectionAngle(LONG x0, LONG z0, LONG x1, LONG z1);
#define Direction_ck getDirectionAngle
extern INT randByte(VOID);
#define Rnd randByte

/**
 * Scans enemies for a player weapon attack, checks hit boxes and line of sight, applies damage to the
 * nearest valid target, and returns the hit part code.
 */
ULONG processWeaponAttackHit(ENEMY_WORK *pEm, ULONG W_no, ATTACK_WEAPON_TBL *At_tbl_top)
{
    register UINT Enemy_num;                 // G.Enemy_num; 0 skips the check
    register UINT seq_tbl;                   // At_seq_top[].Tbl_no, reused as the Damage_cnt temp after the scan
    register UINT hit_flg;                   // hit code of the target: (part << 3) + box bit (1, 2 or 4); 0 = no hit
    UINT best_flg = 0;                       // hit_flg of the nearest target hit
    register ATTACK_WORK3* pAt_work;         // At_work_top[seq_tbl]
    ENEMY_WORK** ppTgt;                      // cursor over G.pEnemy, from slot 2 to G.ppEnemy_end
    register LONG ang_dif;                   // direction to the best target minus its facing
    register LONG dist_x;                    // planar x distance to the target
    register LONG dist_z;                    // planar z distance to the target
    ATTACK_WEAPON_EM* pAwe;                  // damage-table row of the target
    ATTACK_WEAPON_EM* pBest_awe;             // damage-table row of the nearest target hit
    UINT best_dist = 0x7FFFFFFF;             // distance to the nearest target hit
    register UINT dist;                      // distance to the target
    register UINT tbl_no;                    // damage-table column, the box that hit (0, 1 or 2)
    register ENEMY_WORK* pBest_em = NULL;    // nearest target hit
    register ENEMY_WORK* pTgt;               // target being tested
    register UINT Hit_parts;                 // part code of the latest part match; the return value is this + 1
    UINT best_part;                          // Hit_parts of the nearest target hit
    register UINT mm_rng;                    // height band size, ck_min - ck_max
    LONG ck_min;                             // Set_MinMax *pMin, bottom (larger y) of the band
    LONG ck_max;                             // Set_MinMax *pMax, top (smaller y) of the band
    register LONG step;                      // Set_MinMax return, a third of the band (negative)
    register UINT ck_idx;                    // W_at_ck row, 1 when the box's Ck bit 3 is set
    register UINT ck_off;                    // W_at_ck column base for the height third
    register UINT part_mask;                 // hit-part bits of the target
    register INT diff_y;                     // target y minus attacker y
    UINT at_w;                               // target's Atd[0].At_w; a quarter of it widens the boxes' Half_R_z
    VECTOR* pNeck_pos;                       // attacker's neck position
    VECTOR tgt_pt;                           // target point for the line-of-sight test
    VECTOR save_pos;                         // target's x/z, restored after the Atd swap
    SHORT rz_delta;                          // at_w / 4
    INT dl_tmp;                              // temp of the D_life update

    Enemy_num = G.Enemy_num;
    if (Enemy_num == 0)
    {
        return 0;
    }
    if (pEm->Attw_timer == 0)
    {
        pEm->Attw_seq_no++;
        pEm->Attw_timer = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Timer;
    }
    seq_tbl = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
    if (seq_tbl == 0xFF)
    {
        pEm->Attw_timer -= 1;
        return 0;
    }
    if (seq_tbl == 0xFE)
    {
        pEm->Attw_seq_no = 0;
        pEm->Attw_timer = At_tbl_top->At_seq_top->Timer;
        seq_tbl = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
        if (seq_tbl == 0xFF)
        {
            return 0;
        }
    }
    if (pEm->Attw_timer == 0xFF)
    {
        return 0;
    }
    ppTgt = &G.pEnemy[2];
    pAt_work = &At_tbl_top->At_work_top[seq_tbl];
    pNeck_pos = (VECTOR*)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t;
    do
    {
        pTgt = *ppTgt;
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
        tgt_pt.vx = pTgt->Atd[0].X;
        tgt_pt.vy = pTgt->pSin_parts_ptr[pTgt->Neck_no].Workm.t[1];
        tgt_pt.vz = pTgt->Atd[0].Z;
        if (Sca_ck_line(pNeck_pos, &tgt_pt, SCA_WEP, SCA_LINE_3D))
        {
            ppTgt++;
            continue;
        }
        hit_flg = 0;
        at_w = pTgt->Atd[0].At_w;
        rz_delta = (SHORT)((INT)at_w >> 2);
        pAt_work->Half0_R_z += rz_delta;
        pAt_work->Half1_R_z += rz_delta;
        pAt_work->Half2_R_z += rz_delta;
        pAt_work->R0_x += pTgt->Eff_at_r >> 2;
        save_pos.vx = pTgt->Pos_x;
        save_pos.vz = pTgt->Pos_z;
        pTgt->Pos_x = pTgt->Atd[0].X;
        pTgt->Pos_z = pTgt->Atd[0].Z;
        pTgt->Damage_flg &= DAMAGE_FLG_FIXED_CLEAR_MASK;
        diff_y = pTgt->Pos_y - pEm->Pos_y;
        pAwe = pEnemy_damage_tbl[pTgt->Id - PLD_COUNT];
        pAwe += W_no >> 0x10;
        part_mask = pTgt->Be_flg >> EM_BE_HIT_PART_SHIFT & (EM_BE_HIT_PART_MASK >> EM_BE_HIT_PART_SHIFT);
        if (part_mask)
        {
            if (pAt_work->Ck_kin)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_kin, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    SetWepCkRow(ck_idx, pAt_work->Ck_kin);
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off0_x))
                    {
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 1;
                        }
                    }
                }
            }
            if (pAt_work->Ck_tyu)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_tyu, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    SetWepCkRow(ck_idx, pAt_work->Ck_tyu);
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off1_x))
                    {
                        hit_flg = 0;
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 2;
                        }
                    }
                }
            }
            if (pAt_work->Ck_en)
            {
                step = Set_MinMax(pAwe, pAt_work->Ck_en, &ck_max, &ck_min);
                mm_rng = ck_min - ck_max;
                if (diff_y - ck_max <= mm_rng)
                {
                    SetWepCkRow(ck_idx, pAt_work->Ck_en);
                    ck_off = 6;
                    if (diff_y >= ck_min + step * 2)
                    {
                        ck_off = 3;
                    }
                    if (diff_y >= ck_min + step)
                    {
                        ck_off = 0;
                    }
                    if (Attack_r_ck0((MODEL_WORK*)&pEm->Attribute, (MODEL_WORK*)&pTgt->Attribute, (ATTACK_WORK*)&pAt_work->Off2_x))
                    {
                        hit_flg = 0;
                        if (W_at_ck[ck_idx][ck_off + 2] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 2] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                        if (W_at_ck[ck_idx][ck_off + 1] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 1] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                        if (W_at_ck[ck_idx][ck_off + 0] & part_mask)
                        {
                            Hit_parts = W_at_ck[ck_idx][ck_off + 0] >> 1;
                            hit_flg = (Hit_parts << 3) + 4;
                        }
                    }
                }
            }
            pTgt->Damage_flg |= hit_flg;
            if (hit_flg)
            {
                dist_x = pEm->Pos_x - pTgt->Pos_x;
                dist_z = pEm->Pos_z - pTgt->Pos_z;
                dist = SquareRoot0(dist_x * dist_x + dist_z * dist_z);
                if (dist < best_dist)
                {
                    best_dist = dist;
                    pBest_em = pTgt;
                    best_flg = hit_flg;
                    pBest_awe = pAwe;
                    best_part = Hit_parts;
                }
            }
        }
        rz_delta = (SHORT)((INT)at_w >> 2);
        pAt_work->Half0_R_z -= rz_delta;
        pAt_work->Half1_R_z -= rz_delta;
        pAt_work->Half2_R_z -= rz_delta;
        pAt_work->R0_x -= pTgt->Eff_at_r >> 2;
        pTgt->Pos_x = save_pos.vx;
        pTgt->Pos_z = save_pos.vz;
        ppTgt++;
    } while (ppTgt != G.ppEnemy_end);
    pEm->Attw_timer -= 1;
    if (W_no & WEP_AT_NO_DAMAGE)
    {
        return (ULONG)pBest_em;
    }
    if (!pBest_em)
    {
        return 0xFF;
    }
    if (best_flg & 2)
    {
        tbl_no = 1;
    }
    else
    {
        tbl_no = 0;
    }
    if (best_flg & 4)
    {
        tbl_no = 2;
    }
    if ((W_no >> 0x10) == ITEM_19 - 1)
    {
        if (!((Rnd() >> (Rnd() & 3)) & 0xF))
        {
            pBest_awe -= ITEM_19 - ITEM_05;
            W_no = WEP_AT(ITEM_06, 0);
        }
        else
        {
            pBest_awe -= ITEM_19 - ITEM_02;
            W_no = WEP_AT(ITEM_03, 0);
        }
    }
    pBest_em->Life -= (pBest_awe->Damage >> (tbl_no * 10)) & 0x3FF;
    pBest_em->Tmp_routine = *(ULONG*)&pBest_em->Routine_0;
    *(ULONG*)&pBest_em->Routine_0 = EM_R0_DAMAGE;
    if (pBest_em->Life < 0)
    {
        *(ULONG*)&pBest_em->Routine_0 = EM_R0_DIE;
    }
    // D_life of the hit part minus its SubDamage, held at -1 once negative; the casts and the sign test
    // through dl_tmp * 0x1000000 are shaped for code generation
    if ((best_part == 0) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_d - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_d = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_d = -1;
    }
    if ((best_part == 1) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_c - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_c = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_c = -1;
    }
    if ((best_part == 2) && (dl_tmp = (UINT)(UCHAR)pBest_em->D_life_u - (pBest_awe->SubDamage >> tbl_no * 3 & 7), pBest_em->D_life_u = (CHAR)dl_tmp, dl_tmp * 0x1000000 < 0))
    {
        pBest_em->D_life_u = -1;
    }
    ang_dif = Direction_ck(pEm->Pos_x, pEm->Pos_z, pBest_em->Pos_x, pBest_em->Pos_z);
    ang_dif -= pBest_em->Cdir_y;
    if (((ang_dif + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
    }
    if (((ang_dif + (ANGLE_90 + ANGLE_45)) & ANGLE_MASK) < ANGLE_90)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_LEFT;
    }
    if (((ang_dif - ANGLE_45) & ANGLE_MASK) < ANGLE_90)
    {
        pBest_em->Damage_flg |= DAMAGE_FLG_HIT_RIGHT;
    }
    pBest_em->Damage_no = tbl_no * 3 + best_part;
    pBest_em->Routine_1 = (W_no >> 0x10) + 1;
    pBest_em->Damage_cnt &= DAMAGE_CNT_HOLD;
    seq_tbl = pBest_em->Damage_cnt | ((pBest_awe->SubDamage >> (tbl_no * 7 + 9)) & DAMAGE_CNT_MASK); // seq_tbl is reused as the temp
    pBest_em->Damage_cnt = seq_tbl;
    return Hit_parts + 1;
}

