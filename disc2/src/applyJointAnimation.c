/* identical to applyJointAnimation in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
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

typedef struct JOINT_P
{
    UCHAR Move_no;
    UCHAR Move_cnt;
    UCHAR Hokan_flg;
    UCHAR P0_parts_no;
    UINT On_parts_flg;
    MATRIX P0_m;
    SVECTOR P0_sv;
} JOINT_P;

typedef struct ENEMY_WORK
{
    UCHAR pad0[0x198];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad1[0x1DE - 0x19C];
    SHORT Parts0_pos_y;
    UCHAR pad2[0x248 - 0x1E0];
} ENEMY_WORK;

typedef struct GSt
{
    UCHAR pad0[0x2148];
    ENEMY_WORK* pEm;
} GSt;

extern GSt gGpuWork;
#define G gGpuWork
extern VOID RotMatrix(SVECTOR* p, MATRIX* m);

#define JOINT_LATE_DIR 0xFFFF0000
#define JOINT_LATE_RATE 0xFFFF
#define SEQ_KEY_MASK 0x00000FFF
#define ONE 4096
#define ANGLE_360 4096
#define ANGLE_180 (ANGLE_360 / 2)
#define ANGLE_MASK (ANGLE_360 - 1)
#define PartsW(Addr) ((PARTS_W*)(Addr))

#define SEQ_ENTRY(ptr, f_num, base, pW, flg)                            \
{                                                                       \
    ptr = (ULONG*)base + (pW)->Move_no;                                 \
    f_num = *ptr & 0xFFFF;                                              \
    if ((flg & JOINT_LATE_DIR) != 0)                                    \
    {                                                                   \
        ptr = (ULONG*)(base + (*ptr >> 16)) + (LONG)(f_num - (pW)->Move_cnt - 1); \
    }                                                                   \
    else                                                                \
    {                                                                   \
        ptr = (ULONG*)(base + (*ptr >> 16)) + (pW)->Move_cnt;           \
    }                                                                   \
}
#define KAN_XY0(a)          (((a) & 0xFFF) | (((a) & 0xFFF000) << 4))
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
#define HOKAN_BLEND(a, b, out, wa, wb, ck, ck1, ck2)                    \
{                                                                       \
    *(LONG*)&(a)->vx &= 0x0FFF0FFF;                                     \
    (a)->vz &= ANGLE_MASK;                                              \
    gte_lddp(wa);                                                       \
    gte_ldsv(a);                                                        \
    ck = (b)->vx - (a)->vx + ANGLE_180;                                 \
    ck1 = (b)->vy - (a)->vy + ANGLE_180;                                \
    ck2 = (b)->vz - (a)->vz + ANGLE_180;                                \
    if (ck > ANGLE_360)                                                 \
    {                                                                   \
        (b)->vx += (ck & 0x8000) ? ANGLE_360 : -ANGLE_360;              \
    }                                                                   \
    if (ck1 > ANGLE_360)                                                \
    {                                                                   \
        (b)->vy += (ck1 & 0x8000) ? ANGLE_360 : -ANGLE_360;             \
    }                                                                   \
    if (ck2 > ANGLE_360)                                                \
    {                                                                   \
        (b)->vz += (ck2 & 0x8000) ? ANGLE_360 : -ANGLE_360;             \
    }                                                                   \
    gte_gpf12_b();                                                      \
    gte_lddp(wb);                                                       \
    gte_ldsv(b);                                                        \
    gte_gpl12();                                                        \
    gte_stsv(out);                                                      \
}

/**
 * Applies one frame of a joint animation: expands the packed 12-bit rotation data from the Kan motion
 * table onto the flagged model parts, blends toward the target angles when interpolation is active,
 * and rebuilds each part's matrix. Advances the joint's move counter and returns 1 when the current
 * move ends, else 0.
 */
ULONG applyJointAnimation(JOINT_P* pJoint, ULONG pKanData, ULONG pSeqData, ULONG lateFlag)
{
    ULONG* data_ptr;
    PARTS_W* pP_ptr1;
    ULONG i;
    ULONG j;
    ULONG hokan;
    VECTOR TV0;
    LONG Pos_y;
    ULONG ck;
    ULONG ck1;
    ULONG ck2;
    ULONG f_num;
    ENEMY_WORK* pEm;
    ULONG* pSeq_ptr;
    ULONG k;
    ULONG Jp_flg;

    SEQ_ENTRY(pSeq_ptr, f_num, pSeqData, pJoint, lateFlag);

    pEm = G.pEm;
    f_num = *(USHORT*)(pSeqData + pJoint->Move_no * 4);

    pP_ptr1 = pEm->pSin_parts_ptr;

    data_ptr = (ULONG*)(pKanData + ((USHORT*)pKanData)[1]);

    data_ptr += (((ULONG*)pKanData)[1] >> 18) * (*pSeq_ptr & SEQ_KEY_MASK);

    Pos_y = ((SHORT*)data_ptr)[1];
    Pos_y *= pEm->Parts0_pos_y;

    pJoint->P0_m.t[1] = Pos_y >> 12;

    j = i = ((USHORT*)pKanData)[2];

    hokan = pJoint->Hokan_flg;

    data_ptr += 3;

    k = pJoint->P0_parts_no;
    Jp_flg = pJoint->On_parts_flg;

    Pos_y = lateFlag & JOINT_LATE_RATE;

    for (pSeqData = (ULONG)pP_ptr1; ;)
    {
        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY0(*data_ptr);
            PartsW(pSeqData)->Rot_z = KAN_Z0(*data_ptr, data_ptr[1]);
        }
        if (k == 0)
        {
            k = -1;
            *(LONG*)&pJoint->P0_sv.vx = KAN_XY0(*data_ptr);
            pJoint->P0_sv.vz = KAN_Z0(*data_ptr, data_ptr[1]);
            RotMatrix(&pJoint->P0_sv, &pJoint->P0_m);
        }

        Jp_flg >>= 1;
        pSeqData += sizeof(PARTS_W);
        data_ptr++;
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY1(*data_ptr);
            PartsW(pSeqData)->Rot_z = KAN_Z1(*data_ptr, data_ptr[1]);
        }
        Jp_flg >>= 1;
        data_ptr++;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY2(*data_ptr);
            PartsW(pSeqData)->Rot_z = KAN_Z2(data_ptr[1]);
        }
        Jp_flg >>= 1;
        data_ptr++;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY3(*data_ptr, data_ptr[1]);
            PartsW(pSeqData)->Rot_z = KAN_Z3(data_ptr[1]);
        }
        Jp_flg >>= 1;
        data_ptr++;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY4(*data_ptr, data_ptr[1]);
            PartsW(pSeqData)->Rot_z = (data_ptr[1] << 12) >> 20;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY5(*data_ptr, data_ptr[1]);
            PartsW(pSeqData)->Rot_z = KAN_Z5(data_ptr[1]);
        }
        Jp_flg >>= 1;
        data_ptr++;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        data_ptr++;
        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY6(data_ptr[-1], *data_ptr, *data_ptr);
            PartsW(pSeqData)->Rot_z = KAN_Z6(*data_ptr);
        }
        Jp_flg >>= 1;
        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }

        data_ptr++;
        if (Jp_flg & 1)
        {
            *(LONG*)&PartsW(pSeqData)->Rot_x = KAN_XY7(data_ptr[-1], *data_ptr, *data_ptr);
            PartsW(pSeqData)->Rot_z = KAN_Z7(*data_ptr);
        }
        Jp_flg >>= 1;
        data_ptr++;

        pSeqData += sizeof(PARTS_W);
        if (--i == 0)
        {
            break;
        }
    }

    Jp_flg = pJoint->On_parts_flg;
    if (!hokan)
    {
        do
        {
            if (Jp_flg & 1)
            {
                *(LONG*)&pP_ptr1->Cdir_x = *(LONG*)&pP_ptr1->Rot_x;
                pP_ptr1->Cdir_z = pP_ptr1->Rot_z;
                RotMatrix((SVECTOR*)&pP_ptr1->Rot_x, (MATRIX*)pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;
        } while (--j);
    }
    else
    {
        do
        {
            if (Jp_flg & 1)
            {
                HOKAN_BLEND((SVECTOR*)&pP_ptr1->Cdir_x, (SVECTOR*)&pP_ptr1->Rot_x, (SVECTOR*)&pP_ptr1->Cdir_x, Pos_y, ONE - Pos_y, ck, ck1, ck2);
                RotMatrix((SVECTOR*)&pP_ptr1->Cdir_x, (MATRIX*)pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;

            pJoint->Hokan_flg--;
        } while (--j);
    }

    if (++pJoint->Move_cnt >= f_num)
    {
        pJoint->Move_cnt = 0;
        return 1;
    }

    return 0;
}
