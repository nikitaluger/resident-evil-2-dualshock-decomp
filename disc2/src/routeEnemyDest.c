/* identical to func_8004AB60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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

typedef struct ROOM_WORK
{
    UCHAR pad0[0x38];
    SHORT* pBlock;
} ROOM_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* pRoom;
    UCHAR pad1[0x2148 - 0x2140];
    ENEMY_WORK* pEm;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork

extern ULONG isqrt(ULONG v);
#define SquareRoot0 isqrt
extern VOID OuterProduct0(VECTOR* a, VECTOR* b, VECTOR* c);
#define OuterProduct0 OuterProduct0
/**
 * Finds a path between room collision areas for an enemy and sets its destination to the first
 * waypoint toward the target. Searches area connections to pick the shortest route, then adjusts the
 * waypoint to keep the enemy clear of edge corners.
 */
VOID routeEnemyDest(UCHAR startArea, UCHAR targetArea, SHORT targetX, SHORT targetZ)
{
    USHORT tnari_st[16]; // per-depth stack of neighbour-area masks still to try
    USHORT* tnari_pt;    // top of tnari_st
    USHORT tuuka_st[16]; // per-depth stack of masks of the areas on the path
    USHORT* tuuka_pt;    // top of tuuka_st
    USHORT target_bit;   // mask bit of the target area
    USHORT ll_st[16];    // per-depth cumulative path length
    USHORT* ll_pt;       // top of ll_st
    SHORT poxz_st[34];   // per-depth waypoint x/z pairs, plus the target pair past the top
    SHORT* poxz_pt;      // top of poxz_st
    UCHAR area_no;       // area at the current search depth
    LONG D6;             // shortest complete path length found so far
    LONG D7;             // length of the candidate path, or the previous area while descending
    SHORT D0;            // x of the waypoint on the edge between two areas
    SHORT D1;            // z of the waypoint on the edge between two areas
    UCHAR root[16];      // area numbers along the current path, one per depth
    UCHAR deep;          // current search depth
    SHORT* pBlock;       // the room's area table
    SHORT* pA;           // area record being left, at its x0
    SHORT* pB;           // area record being entered, at its x0
    VECTOR Tv;           // vector from the enemy to the next waypoint
    VECTOR Tv0;          // best edge's min corner, then its cross product with Tv
    VECTOR Tv1;          // best edge's max corner, then its cross product with Tv
    LONG Min_x;          // min x of the shared edge between two areas
    LONG Min_z;          // min z of the shared edge
    LONG Max_x;          // max x of the shared edge
    LONG Max_z;          // max z of the shared edge
    UCHAR Sflg[16];      // per-depth edge orientation (0 = runs along x, 1 = along z)
    UCHAR flg;           // orientation of the edge being evaluated
    UCHAR* pSf;          // top of Sflg
    UCHAR CkSf;          // orientation of the first edge of the best path
    SHORT MinMax[64];    // per-depth min/max corners of each edge, 4 SHORTs per depth
    SHORT* pMM;          // top of MinMax
    LONG dest_x;         // x of the first waypoint of the best path
    LONG dest_z;         // z of the first waypoint of the best path
    LONG next_x;         // x of the second waypoint of the best path
    LONG next_z;         // z of the second waypoint of the best path
    ENEMY_WORK* pEm;     // the enemy being routed (G.pEm)
    LONG Ck;             // |slope| of the path to dest, 4.12 fixed point
    LONG Em_r_x;         // delta for the slope, then the x inset of the edge ends
    LONG Em_r_z;         // z inset of the edge ends
    LONG edge_radius;    // inset and offset, 800; doubled to flip a -800 offset to +800
    LONG edge_side;      // pA[3] - pB[1]; zero when pA's max z meets pB's min z
    LONG area_mask;      // ~(1 << area_no), clears the chosen area from *tnari_pt

    edge_radius = 800;

    pBlock = G.pRoom->pBlock;

    pEm = G.pEm;

    target_bit = 1 << targetArea;

    tnari_pt = tnari_st;
    tuuka_pt = tuuka_st;

    ll_pt = ll_st;
    poxz_pt = poxz_st;
    pMM = MinMax;
    pSf = Sflg;

    *tuuka_pt = 1 << startArea;

    *tnari_pt = pBlock[startArea * 6 + 7];
    poxz_pt[0] = pEm->Pos_x;
    poxz_pt[1] = pEm->Pos_z;
    area_no = startArea;
    *ll_pt = 0;
    D6 = 2147483647;
    root[0] = area_no;
    deep = 0;

    while (*tnari_st || tnari_pt != tnari_st)
    {
        if (!*tnari_pt)
        {
            tuuka_pt--;
            tnari_pt--;
            ll_pt--;
            poxz_pt -= 2;
            deep--;
            pMM -= 4;

            area_no = root[deep];
            pSf--;
            continue;
        }

        if (target_bit & *tnari_pt)
        {
            *tnari_pt &= ~target_bit;

            pA = pBlock + area_no * 6 + 2;
            pB = pBlock + targetArea * 6 + 2;

            edge_side = pA[3] - pB[1];
            Min_z = pA[1];
            if (Min_z == pB[3] || !edge_side)
            {
                do
                {
                    D1 = pA[1];
                    if (!edge_side)
                    {
                        do
                        {
                            D1 = pA[3];
                        } while (0);
                    }
                } while (0);

                Max_z = Min_z = D1;

                Min_x = pA[0];
                if (Min_x < pB[0])
                {
                    Min_x = pB[0];
                }
                Max_x = pA[2];
                if (pB[2] < Max_x)
                {
                    Max_x = pB[2];
                }
                D0 = (ULONG)(Min_x + Max_x) >> 1;

                flg = 0;
            }
            else
            {
                D0 = pA[0];
                if (pA[2] == pB[0])
                {
                    D0 = pB[0];
                }

                Max_x = Min_x = D0;

                if (Min_z < pB[1])
                {
                    Min_z = pB[1];
                }
                Min_z |= Min_z & 3; // no effect on the value; the copy of this branch below lacks it
                Max_z = pA[3];
                if (pB[3] < Max_z)
                {
                    Max_z = pB[3];
                }
                D1 = (ULONG)(Min_z + Max_z) >> 1;
                flg = 1;
            }

            pMM[4] = Min_x;
            pMM[5] = Min_z;
            pMM[6] = Max_x;
            pMM[7] = Max_z;
            pSf[1] = flg;

            poxz_pt[2] = D0;
            poxz_pt[3] = D1;
            poxz_pt[4] = targetX;
            poxz_pt[5] = targetZ;

            D7 = *ll_pt + SquareRoot0(((poxz_pt[0] - D0) >> 3) * ((poxz_pt[0] - D0) >> 3) + ((poxz_pt[1] - D1) >> 3) * ((poxz_pt[1] - D1) >> 3)) + SquareRoot0(((targetX - D0) >> 3) * ((targetX - D0) >> 3) + ((targetZ - D1) >> 3) * ((targetZ - D1) >> 3));

            root[deep + 1] = targetArea;

            if (D7 < D6)
            {
                D6 = D7;

                // overwrites area_no, the area the next descent leaves, with the path's first area
                area_no = root[1];
                dest_x = poxz_st[2];
                dest_z = poxz_st[3];
                Tv0.vx = MinMax[4];
                Tv0.vz = MinMax[5];
                Tv1.vx = MinMax[6];
                Tv1.vz = MinMax[7];
                CkSf = Sflg[1];
                next_x = poxz_st[4];
                next_z = poxz_st[5];
            }
        }
        else
        {
            D7 = area_no;

            for (area_no = 0; !((*tnari_pt >> area_no) & 1); area_no++)
            {
            }

            ll_pt++;
            poxz_pt += 2;
            pMM += 4;
            do
            {
                area_mask = 1 << area_no;
                area_mask = ~area_mask;
            } while (0);
            *tnari_pt &= area_mask;
            pSf++;

            pA = pBlock + D7 * 6 + 2;
            pB = pBlock + area_no * 6 + 2;

            edge_side = pA[3] - pB[1];
            Min_z = pA[1];
            if (Min_z == pB[3] || !edge_side)
            {
                do
                {
                    D1 = pA[1];
                    if (!edge_side)
                    {
                        do
                        {
                            D1 = pA[3];
                        } while (0);
                    }
                } while (0);

                Max_z = Min_z = D1;

                Min_x = pA[0];
                if (Min_x < pB[0])
                {
                    Min_x = pB[0];
                }
                Max_x = pA[2];
                if (pB[2] < Max_x)
                {
                    Max_x = pB[2];
                }
                D0 = (ULONG)(Min_x + Max_x) >> 1;

                flg = 0;
            }
            else
            {
                D0 = pA[0];
                if (pA[2] == pB[0])
                {
                    D0 = pB[0];
                }

                Max_x = Min_x = D0;

                if (Min_z < pB[1])
                {
                    Min_z = pB[1];
                }
                Max_z = pA[3];
                if (pB[3] < Max_z)
                {
                    Max_z = pB[3];
                }
                D1 = (ULONG)(Min_z + Max_z) >> 1;
                flg = 1;
            }

            pMM[0] = Min_x;
            pMM[1] = Min_z;
            pMM[2] = Max_x;
            pMM[3] = Max_z;
            *pSf = flg;

            *ll_pt = ll_pt[-1] + __builtin_abs(poxz_pt[-2] - D0) + __builtin_abs(poxz_pt[-1] - D1);

            poxz_pt[0] = D0;
            poxz_pt[1] = D1;
            deep++;
            root[deep] = area_no;

            tnari_pt++;
            tuuka_pt++;
            *tuuka_pt = tuuka_pt[-1] | (1 << area_no);
            *tnari_pt = pBlock[area_no * 6 + 7] & ~*tuuka_pt;
        }
    }

    if (!CkSf)
    {
        Em_r_x = dest_z - pEm->Pos_z;
        if (Em_r_x)
        {
            Ck = ((dest_x - pEm->Pos_x) << 12) / Em_r_x;
        }
        else
        {
            Ck = 2147483647;
        }
        if (Ck < 0)
        {
            Ck = -Ck;
        }

        if (Ck > 10000)
        {
            dest_z -= 800;
            if (Em_r_x < 0)
            {
                dest_z += edge_radius * 2;
            }
        }

        Em_r_x = 800;

        Em_r_z = 0;
    }
    else
    {
        Em_r_x = dest_x - pEm->Pos_x;
        if (Em_r_x)
        {
            Ck = ((dest_z - pEm->Pos_z) << 12) / Em_r_x;
        }
        else
        {
            Ck = 2147483647;
        }
        if (Ck < 0)
        {
            Ck = -Ck;
        }

        if (Ck > 10000)
        {
            dest_x -= 800;
            if (Em_r_x < 0)
            {
                dest_x += edge_radius * 2;
            }
        }

        Em_r_x = 0;
        Em_r_z = 800;
    }

    Tv.vx = next_x - pEm->Pos_x;
    Tv.vy = 0;
    Tv.vz = next_z - pEm->Pos_z;
    Tv0.vx -= pEm->Pos_x - Em_r_x;
    Tv0.vy = 0;
    Tv0.vz -= pEm->Pos_z - Em_r_z;
    Tv1.vx -= pEm->Pos_x + Em_r_x;
    Tv1.vy = 0;
    Tv1.vz -= pEm->Pos_z + Em_r_z;

    OuterProduct0(&Tv0, &Tv, &Tv0);
    OuterProduct0(&Tv1, &Tv, &Tv1);

    if ((Tv0.vy & 0x80000000) != (Tv1.vy & 0x80000000))
    {
        dest_x = next_x;
        dest_z = next_z;
    }

    pEm->Dest_x = dest_x;
    pEm->Dest_z = dest_z;
}
