/* identical to func_80037F60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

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

typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;
    UCHAR pad0[0x84 - 4];
    AT_DATA Atd[4];
    UCHAR pad1[0x1F8 - 0x84 - 0x80];
} OBJ_MODEL_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x413C];
    OBJ_MODEL_WORK Ob_model[32];
    OBJ_MODEL_WORK* pObj_work_end;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork

extern OBJ_MODEL_WORK* findObjectUnderEnemy(ENEMY_WORK* pEm, AT_DATA* pEat);
#define Oma_get_on_om findObjectUnderEnemy
extern VOID pullEnemyOntoObjectX(ENEMY_WORK* pEm, AT_DATA* pOat, LONG X2, LONG W);
#define Oma_pull_hosei_x pullEnemyOntoObjectX
extern VOID pullEnemyOntoObjectZ(ENEMY_WORK* pEm, AT_DATA* pOat, LONG Z2, LONG D);
#define Oma_pull_hosei_z pullEnemyOntoObjectZ

#define OutsideExtent(ofs, half) ((ULONG)((ofs) + (half)) > (ULONG)((half) * 2))
#define InsideExtent(ofs, half)  ((ULONG)((ofs) + (half)) < (ULONG)((half) * 2))
#define BitsTurnedOn(now, old)   (((old) ^ (now)) & (now))
#define OmClimbable(p)           (((p)->Be_flg & (OM_ENABLED | OM_MV)) == (OM_ENABLED | OM_MV))
#define OMA_XOR_OM(p, key, tmp)  ((OBJ_MODEL_WORK*)((((tmp) = ((ULONG)(p) ^ (ULONG)(key)) + 4UL) - 4UL) ^ (ULONG)(key)))
#define UnchangedAddr(addr, x)   ((addr) | ((addr) & (ULONG)(x)))

#define OM_ENABLED (1UL << 0)
#define OM_NO_COLLISION (1UL << 1)
#define OM_MV (1UL << 8)
#define EM_BE_OBJ_INTERACT (1UL << 6)
#define OMA_OFF_X 1
#define OMA_OFF_Z 2
#define OMA_PULL_OM 1
#define OMA_PULL_OM2 2
#define OMA_PULL_BOTH (OMA_PULL_OM | OMA_PULL_OM2)
/**
 * Keeps an actor standing on an object model (a box or platform) from sliding off its top: when the
 * actor's collision box leaves the top edge, it looks for a neighbouring climbable object at the same
 * height and either slides the actor back onto the top or moves it onto the neighbour. Finally it
 * re-resolves which object the actor is standing on.
 */
VOID objEnemySlideCorrection(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    register LONG X;               // X offset of the object from the enemy's previous-frame box, then scratch
    register LONG Z;               // same on Z
    register LONG W;               // largest X centre distance that counts as on top: object half-width less half the enemy W
    register LONG D;               // same on Z
    register LONG X2;              // object X minus enemy box X
    register LONG Z2;              // object Z minus enemy box Z
    register LONG Now_at;          // OMA_OFF_*: axes on which the enemy is off the object top this frame
    register LONG Old_at;          // same, at the previous-frame position
    register AT_DATA* pOat;        // box of the object the enemy stands on
    register AT_DATA* pOat2;       // box of the neighbouring object under test
    register AT_DATA* pEat;        // the enemy's box
    register OBJ_MODEL_WORK* pOm2; // neighbouring object under test
    register LONG Bak;             // enemy position before a correction, then scratch
    ULONG atd_addr;                      // address of pOm2->Atd, turned into pOat2 by "x | (x & mask)"
    ULONG om_addr;                       // pOm2 as an integer, for the OR/AND and XOR address expressions
    SVECTOR Dead_vec = { 200, 0, 0, 0 }; // never read
    VECTOR Jump_pos;                     // unused; reserves a stack slot

    Dead_vec.vx += pEm->Atd[0].At_w;
    if (pEm->Be_flg & EM_BE_OBJ_INTERACT)
    {
        return;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return;
    }

    pEat = pEm->Atd;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
    if (pEm->pOn_om != pOm)
    {
        return;
    }

    pOat = pOm->Atd;
    X2 = pOat->X - pEm->Atd[0].X;
    Z2 = pOat->Z - pEm->Atd[0].Z;
    D = -(pEm->Atd[0].W >> 1);
    W = D + pOat->W;
    D += pOat->D;

    // OMA_OFF_X / OMA_OFF_Z, now and last frame
    Now_at = OutsideExtent(X2, W);
    if (OutsideExtent(Z2, D))
    {
        Now_at |= OMA_OFF_Z;
    }

    X = pEm->Old_x2 + pEm->Atd[0].Ofs_x;
    X = pOat->X - X;
    Z = pEm->Atd[0].Ofs_z;
    Z = pOat->Z - (pEm->Old_z2 + Z);
    Old_at = OutsideExtent(X, W);
    if (OutsideExtent(Z, D))
    {
        Old_at |= OMA_OFF_Z;
    }

    {
        LONG WW;       // combined half-width of both objects plus 200
        LONG DD1;      // Z extent of the object top, then scratch
        LONG DD2;      // Z extent of the neighbour
        LONG Flg;      // OMA_PULL_* bits; also a scratch for the sign test and address terms
        ULONG own_w;   // pOat->W
        ULONG other_w; // pOm2->Atd[0].W

        // off the top on X: look for a neighbour of the same top height
        if (Now_at & OMA_OFF_X)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if (!OmClimbable(pOm2))
                {
                    continue;
                }
                if (pOm2->Be_flg & OM_NO_COLLISION)
                {
                    continue;
                }

                atd_addr = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(UnchangedAddr(atd_addr, Z2));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                DD1 = pOat->D + pOm2->Atd[0].D - pEat->W;
                if (!InsideExtent(pOm2->Atd[0].Z - pOat->Z, DD1))
                {
                    continue;
                }

                DD1 = pOm2->Atd[0].D;
                if (OutsideExtent(pOm2->Atd[0].Z - pEat->Z, DD1))
                {
                    continue;
                }

                DD1 = pOat->X;
                Flg = DD1 - pOm2->Atd[0].X;

                own_w = pOat->W;
                other_w = pOm2->Atd[0].W;
                other_w |= other_w & 3;
                WW = own_w + other_w + 200;
                if (OutsideExtent(pOm2->Atd[0].X - DD1, WW) || (Flg ^= X2) <= 0)
                {
                    continue;
                }

                DD2 = -(pEat->D >> 1);
                DD1 = DD2 + pOat->D;
                DD2 += pOm2->Atd[0].D;

                Flg = InsideExtent(pOat->Z - pEat->Z, DD1);
                if (InsideExtent(pOm2->Atd[0].Z - pEat->Z, DD2))
                {
                    Flg |= OMA_PULL_OM2;
                }

                if (Flg == OMA_PULL_BOTH)
                {
                    Bak = pEm->Old_z2 + pEat->Ofs_z;
                    Flg = OutsideExtent(pOat->Z - Bak, DD1);
                    if (OutsideExtent(pOm2->Atd[0].Z - Bak, DD2))
                    {
                        Flg |= OMA_PULL_OM2;
                    }

                    if (Flg == 0)
                    {
                        return;
                    }

                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                if (Old_at == 0 && (Flg & OMA_PULL_OM))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }

                Now_at = OMA_OFF_Z;

                if (Flg == OMA_PULL_OM)
                {
                    om_addr = (ULONG)pOm2;
                    Oma_pull_hosei_z(pEm, pOat2, ((OBJ_MODEL_WORK*)(UnchangedAddr(om_addr, Old_at)))->Atd[0].Z - pEat->Z, D);
                    return;
                }

                Bak = pEm->Old_z2 + pEat->Ofs_z;
                if (InsideExtent(pOat->Z - Bak, DD1) && InsideExtent(OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].Z - Bak, DD2))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if ((Z2 ^ (pOat->Z - OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].Z)) < 0)
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                }
            }
        }
    }

    {
        LONG DD;       // combined half-depth of both objects plus 200
        LONG WW1;      // X extent of the object top, then scratch
        LONG WW2;      // X extent of the neighbour, then scratch
        LONG Flg;      // OMA_PULL_* bits; also a scratch for the sign test and address terms
        ULONG own_d;   // pOat->D
        ULONG other_d; // pOm2->Atd[0].D

        // off the top on Z: look for a neighbour of the same top height
        if (Now_at & OMA_OFF_Z)
        {
            for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
            {
                if (pOm2 == pOm)
                {
                    continue;
                }
                if (!OmClimbable(pOm2))
                {
                    continue;
                }
                if (pOm2->Be_flg & OM_NO_COLLISION)
                {
                    continue;
                }

                atd_addr = (ULONG)pOm2->Atd;
                pOat2 = (AT_DATA*)(UnchangedAddr(atd_addr, pEat));
                if (pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h)
                {
                    continue;
                }

                WW1 = pOat->W + pOm2->Atd[0].W - pEat->W;
                if (!InsideExtent(pOm2->Atd[0].X - pOat->X, WW1))
                {
                    continue;
                }

                WW1 = pOm2->Atd[0].W;
                if (OutsideExtent(pOm2->Atd[0].X - pEat->X, WW1))
                {
                    continue;
                }

                WW2 = pOat->Z;
                Flg = WW2 - pOm2->Atd[0].Z;

                own_d = pOat->D;
                other_d = pOm2->Atd[0].D;
                other_d |= other_d & 3;
                DD = own_d + other_d + 200;
                if (OutsideExtent(pOm2->Atd[0].Z - WW2, DD) || (Flg ^= Z2) <= 0)
                {
                    continue;
                }

                WW2 = -(pEat->W >> 1);
                WW1 = WW2 + pOat->W;
                WW2 += pOm2->Atd[0].W;

                Flg = InsideExtent(pOat->X - pEat->X, WW1);
                if (InsideExtent(pOm2->Atd[0].X - pEat->X, WW2))
                {
                    Flg |= OMA_PULL_OM2;
                }

                if (Flg == OMA_PULL_BOTH)
                {
                    X = pEm->Old_x2 + pEat->Ofs_x;
                    Flg = InsideExtent(pOat->X - X, WW1);
                    if (InsideExtent(pOm2->Atd[0].X - X, WW2))
                    {
                        Flg |= OMA_PULL_OM2;
                    }

                    if (Flg == OMA_PULL_BOTH)
                    {
                        return;
                    }

                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                Now_at = OMA_OFF_X;

                if (Old_at == 0 && (Flg & OMA_PULL_OM))
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                    return;
                }

                if (Flg == OMA_PULL_OM)
                {
                    om_addr = (ULONG)pOm2;
                    Oma_pull_hosei_x(pEm, pOat2, ((OBJ_MODEL_WORK*)(UnchangedAddr(om_addr, X2)))->Atd[0].X - pEat->X, W);
                    return;
                }

                X = pEm->Old_x2 + pEat->Ofs_x;
                if (InsideExtent(pOat->X - X, WW1) && InsideExtent(OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].X - X, WW2))
                {
                    Oma_pull_hosei_x(pEm, pOat, X2, W);
                    return;
                }
                if ((X2 ^ (pOat->X - OMA_XOR_OM(pOm2, Flg, om_addr)->Atd[0].X)) < 0)
                {
                    Oma_pull_hosei_z(pEm, pOat, Z2, D);
                }
            }
        }
    }

    // stepped off an edge this frame: pull back onto the top
    Now_at = BitsTurnedOn(Now_at, Old_at);

    if (Now_at & OMA_OFF_X)
    {
        Bak = pEm->Pos_x;
        pEm->Pos_x = pOat->X - pEat->Ofs_x + (X2 < 0 ? W : -W);
        pEat->X += pEm->Pos_x - Bak;
    }
    if (Now_at & OMA_OFF_Z)
    {
        Bak = pEm->Pos_z;
        pEm->Pos_z = pOat->Z - pEat->Ofs_z + (Z2 < 0 ? D : -D);
        pEat->Z += pEm->Pos_z - Bak;
    }
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}
