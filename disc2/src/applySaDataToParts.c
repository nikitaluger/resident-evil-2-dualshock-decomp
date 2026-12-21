/* identical to func_8004BAF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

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
    signed char Timer2;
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

typedef struct ENEMY_WORK
{
    UCHAR pad0[0x108];
    ULONG* pKan_t_ptr;
    UCHAR pad1[0x198 - 0x10C];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad2[0x1BC - 0x19C];
    ULONG* pSa_dat;
} ENEMY_WORK;

#define SA_POS_OFS 1
#define SA_POS_STRIDE 2
#define SA_BLK_NUM 2
#define SA_BLK 3
#define SA_WEIGHT_FULL 4095
#define SA_VTX_OFS 0
#define SA_FRM_LEN 1
#define SaBlkWeight(w) ((w) & 0xFFFF)
#define SaBlkFrame(w) ((w) >> 16)
#define SvRead(v, p)             { (v).vx = *(p)++; (v).vy = *(p)++; (v).vz = *(p)++; }
#define SvReadAt(v, p, n)        { (v).vx = (p)[(n) * 3 + 0]; (v).vy = (p)[(n) * 3 + 1]; (v).vz = (p)[(n) * 3 + 2]; }
#define PartsPosReadAt(pP, p, n) { (pP)->Pos_x = (p)[(n) * 3 + 0]; (pP)->Pos_y = (p)[(n) * 3 + 1]; (pP)->Pos_z = (p)[(n) * 3 + 2]; }
#define KanKoOfs(kan)            (*(USHORT*)(kan) & 0xFFFC)
#define KoOfs(e)                 ((e) >> 16)
#define KoNum(e)                 ((e) & 0xFFFF)
#define gte_ldIR0(x)             gte_lddp(x)
#define Gte_gpf12_cop2()         gte_gpf12_b()
#define Gte_gpl12_cop2()         gte_gpl12_b()
#define gte_ScaleSv12(w, v)      { gte_lddp(w); gte_ldsv(v); gte_gpf12(); }
#define gte_ScaleLv12(w, v)      { gte_lddp(w); gte_ldlvl(v); gte_gpf12(); }
#define gte_AddScaleSv12(w, v)   { gte_lddp(w); gte_ldsv(v); gte_gpl12(); }

/**
 * "Applies SA sub-animation blend data to a parts TMD vertex table and linked child part positions
 * using weighted GTE interpolation."
 */
VOID applySaDataToParts(ENEMY_WORK* enemy, PARTS_W* parts)
{
    register LONG i;
    register LONG vertexCount;
    register LONG k;
    register LONG j;
    register LONG P0;
    register LONG P1;
    register LONG Data_byte;
    register LONG Data_byte1;
    register PARTS_W* pO;
    register PARTS_W* pP;
    SVECTOR SA_sv0;
    register SVECTOR* pOrg_sv;
    register SVECTOR* pOrg;
    register ULONG* pT_head;
    register SHORT* S_dat0;
    register SHORT* S_dat_or;
    register SHORT* S_dat2;
    register SHORT* S_dat3;
    register ULONG* ko_link_ptr;
    register ULONG* link_ptr;
    register ULONG Max_parts;
    register UCHAR* kodata;
    register UCHAR* pKo;
    register UCHAR P_no;
    register ULONG blockCount;
    register ULONG blockIndex;
    register ULONG h_no;
    register ULONG* pSa_dat_head;
    register ULONG* pSa_dat;
    ULONG block_head;
    ULONG frame_ofs;
    ULONG head_field;

    blockIndex = 1;

    pT_head = parts->pTmd;
    i = vertexCount = pT_head[1];
    pOrg_sv = pOrg = (SVECTOR*)pT_head[0];

    pSa_dat_head = parts->pSa_dat_head;

    pSa_dat = enemy->pSa_dat;

    S_dat0 = S_dat_or = (SHORT*)(pSa_dat_head[SA_VTX_OFS] + (ULONG)pSa_dat);

    do
    {
        SvRead(*pOrg_sv, S_dat0);
        pOrg_sv++;
        i--;
    } while (i);

    blockCount = *(USHORT*)(pSa_dat_head + SA_BLK_NUM);

    Data_byte = pSa_dat_head[SA_FRM_LEN] / 2;

    pO = (PARTS_W*)-(-((ULONG)enemy->pSin_parts_ptr + (ULONG)Data_byte + (ULONG)Data_byte) + ((ULONG)Data_byte << 1));

    ko_link_ptr = (ULONG*)((UCHAR*)enemy->pKan_t_ptr + (KanKoOfs(enemy->pKan_t_ptr)));

    P_no = parts->Parts_no;
    P_no = (UCHAR)-(-((ULONG)P_no + (ULONG)Data_byte) + (ULONG)Data_byte);
    link_ptr = ko_link_ptr + P_no;
    kodata = pKo = (UCHAR*)ko_link_ptr + KoOfs(*link_ptr);

    S_dat2 = (SHORT*)(pSa_dat[SA_POS_OFS] + (ULONG)pSa_dat);

    Max_parts = *(USHORT*)&enemy->pKan_t_ptr[1];

    if (P_no < Max_parts)
    {
        j = i = KoNum(*link_ptr);
        while ((ULONG)i-- > 0)
        {
            k = *kodata;
            pP = pO + k;

            PartsPosReadAt(pP, S_dat2, k);
            kodata++;
        }
    }

    Data_byte1 = pSa_dat[SA_POS_STRIDE];

    do
    {
        frame_ofs = Data_byte * blockIndex;
        block_head = (ULONG)(pSa_dat_head + blockIndex);

        head_field = (USHORT)-(-(((ULONG*)block_head)[SA_BLK - 1] + block_head + block_head) + (block_head << 1));
        P1 = -(-(head_field + frame_ofs) + frame_ofs);
        P0 = SA_WEIGHT_FULL - P1;

        if (P1)
        {
            S_dat0 = S_dat_or + frame_ofs;

            pOrg_sv = pOrg;

            i = vertexCount;
            do
            {
                gte_ldIR0(P0);
                gte_ldsv(pOrg_sv);

                SA_sv0.vx = *S_dat0++;

                Gte_gpf12_cop2();
                SA_sv0.vy = *S_dat0++;
                SA_sv0.vz = *S_dat0;

                gte_ldIR0(P1);
                gte_ldsv(&SA_sv0);

                i--;
                S_dat0++;
                Gte_gpl12_cop2();

                gte_stsv(pOrg_sv);

                pOrg_sv++;
            } while (i);

            if (P_no + 1 <= Max_parts)
            {
                kodata = pKo;

                head_field = -(-(SaBlkFrame(((ULONG*)block_head)[SA_BLK - 1]) + block_head + block_head + block_head) + block_head * 3);
                h_no = -(-(head_field + frame_ofs + frame_ofs + frame_ofs) + frame_ofs * 3);
                S_dat3 = (SHORT*)((UCHAR*)S_dat2 + Data_byte1 * h_no);

                i = j;
                k = *kodata;
                while ((ULONG)i-- > 0)
                {
                    pP = pO + k;
                    gte_ScaleLv12(P0, &pP->Pos_x);

                    SvReadAt(SA_sv0, S_dat3, k);

                    gte_ldIR0(P1);
                    gte_ldsv(&SA_sv0);

                    kodata++;
                    k = *kodata;
                    Gte_gpl12_cop2();

                    gte_stlvl(&pP->Pos_x);
                }
            }
        }
        blockIndex++;
    } while (--blockCount);
}
