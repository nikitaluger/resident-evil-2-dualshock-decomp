/* identical to blendJointVertexNormals in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
#define ONE 4096
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { USHORT Point; USHORT Per; } JH_TBL;
typedef struct JH_HEAD
{
    UCHAR Parts0_no;
    UCHAR Parts1_no;
    USHORT Vn_num;
    SVECTOR* p0Vec;
    SVECTOR* p0Nor;
    SVECTOR* p0Ovec;
    SVECTOR* p0Onor;
    SVECTOR Parts0_off;
    SVECTOR* p1Vec;
    SVECTOR* p1Nor;
    SVECTOR* p1Ovec;
    SVECTOR* p1Onor;
    SVECTOR Parts1_off;
    JH_TBL* pJh;
} JH_HEAD;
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
typedef struct ENEMY_WORK
{
    UCHAR pad[0x198];
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;
/**
 * Transforms two joint-part vertex/normal sets into world space, then blends them by per-vertex
 * weights into the target TMD vertex and normal tables.
 */
VOID blendJointVertexNormals(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh)
{
    MATRIX* pWm;      // world matrix of the current pass's part
    ULONG i;          // vertex loop counter
    ULONG j;          // Vn_num, reloaded into i between passes and loops
    ULONG no;         // blend target vertex index (pJt->Point)
    ULONG* pTmd;      // TMD data of pH_parts
    ULONG Per2;       // ONE - Pass, the weight of set 1
    SVECTOR* pSv0;    // source vertex, walking
    SVECTOR* pSv1;    // transformed vertex output
    SVECTOR* pSv2;    // original-normal source, then the blended-vertex destination
    SVECTOR* pSv3;    // transformed-normal output, then set 0's blend-normal source
    SVECTOR* pSv4;    // set 1's transformed normal, the second blend-normal source
    SVECTOR* pSv5;    // blended-normal destination (target TMD normal table)
    SVECTOR* pTmp;    // destination of the blended GTE result
    JH_TBL* pJt;      // blend table entry
    PARTS_W* pP;      // part of the current pass (Parts0_no or Parts1_no)
    LONG vx;          // part world x, added to each transformed vertex
    LONG vy;          // part world y, added to each transformed vertex
    LONG vz;          // part world z, added to each transformed vertex
    SVECTOR Tmp;      // never read; reserves 8 bytes of stack
    ULONG Pass;       // pass index (0/1), then the blend weight

    pSv0 = pJhh->p0Ovec;
    pSv1 = pJhh->p0Vec;
    pSv2 = pJhh->p0Onor;
    j = i = pJhh->Vn_num;
    pTmd = pH_parts->pTmd;
    pP = &pEm->pSin_parts_ptr[pJhh->Parts0_no];
    pWm = &pP->Workm;
    pSv3 = pJhh->p0Nor - 1;
    gte_SetRotMatrix(pWm);
    Pass = 0;
    goto pass_top;
pass_1:
    pSv0 = pJhh->p1Ovec;
    pSv1 = pJhh->p1Vec;
    pP = &pEm->pSin_parts_ptr[pJhh->Parts1_no];
    pWm = &pP->Workm;
    pSv2 = pJhh->p0Onor;
    pSv3 = pJhh->p1Nor - 1;
    gte_SetRotMatrix(pWm);
    Pass = 1;
pass_top:
    vx = pP->Workm.t[0];
    vy = pP->Workm.t[1];
    vz = pP->Workm.t[2];
vtx_loop:
        gte_ldv0(pSv0);
        pSv3++;
        pSv0++;
        gte_rtv0_b();
        gte_stsv(pSv1);
        gte_ldv0(pSv2);
        pSv1->vx += vx;
        gte_rtv0_b();
        pSv2++;
        pSv1->vy += vy;
        pSv1->vz += vz;
        pSv1++;
        gte_stsv(pSv3);
    if (--i)
    {
        goto vtx_loop;
    }
    if (!Pass)
    {
        i = j;
        goto pass_1;
    }
    i = j;
    pSv0 = pJhh->p0Vec;
    pSv1 = pJhh->p1Vec;
    pSv2 = (SVECTOR*)pTmd[0];
    pSv3 = pJhh->p0Nor;
    pSv4 = pJhh->p1Nor;
    pSv5 = (SVECTOR*)pTmd[2];
    pJt = pJhh->pJh;
blend_loop:
        no = pJt->Point;
        Pass = pJt->Per;
        if (Pass == ONE)
        {
            *(LONG*)&pSv2[no].vx = *(LONG*)&pSv0->vx;
            *(LONG*)&pSv2[no].vz = *(LONG*)&pSv0->vz;
            *(LONG*)&pSv5[no].vx = *(LONG*)&pSv3->vx;
            *(LONG*)&pSv5[no].vz = *(LONG*)&pSv3->vz;
        }
        else
        {
            if (Pass != 0)
            {
                goto blend_gte;
            }
            *(LONG*)&pSv2[no].vx = *(LONG*)&pSv1->vx;
            *(LONG*)&pSv2[no].vz = *(LONG*)&pSv1->vz;
            *(LONG*)&pSv5[no].vx = *(LONG*)&pSv4->vx;
            *(LONG*)&pSv5[no].vz = *(LONG*)&pSv4->vz;
        }
        pJt++;
        pSv0++;
        pSv1++;
        pSv3++;
        pSv4++;
        i--;
        goto blend_next;
blend_gte:
        gte_lddp(Pass);
        gte_ldsv(pSv0);
        pTmp = &pSv2[no];
        gte_gpf12_b();
        Per2 = ONE - Pass;
        gte_lddp(Per2);
        gte_ldsv(pSv1);
        pJt++;
        i--;
        gte_gpl12_b();
        gte_stsv(pTmp);
        gte_lddp(Pass);
        gte_ldsv(pSv3);
        pSv0++;
        pSv1++;
        gte_gpf12_b();
        pTmp = &pSv5[no];
        gte_lddp(Per2);
        gte_ldsv(pSv4);
        pSv3++;
        pSv4++;
        gte_gpl12_b();
        gte_stsv(pTmp);
blend_next:
        if (i)
        {
            goto blend_loop;
        }
}
