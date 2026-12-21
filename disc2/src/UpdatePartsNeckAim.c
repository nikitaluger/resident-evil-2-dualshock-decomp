/* identical to UpdatePartsNeckAim in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct PARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;
    SHORT N_rot_z;
    SHORT Add_dir_y;
    SHORT Add_dir_z;
    SHORT L_rot_y;
    SHORT L_rot_z;
    UCHAR Sce_add_dir_y;
    UCHAR Sce_add_dir_z;
} PARTS_NECK_FREE_WORK;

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
    UCHAR pad0[0x170];
    SHORT Neck_point_x;
    SHORT Neck_point_y;
    SHORT Neck_point_z;
    UCHAR pad1[0x198 - 0x176];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad2[0x1B8 - 0x19C];
    struct ENEMY_WORK* pEnemy_neck;
    UCHAR pad3[0x1C0 - 0x1BC];
    UCHAR Neck_flg;
    UCHAR Neck_no;
    UCHAR pad4[0x248 - 0x1C2];
} ENEMY_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x3C2C];
    ENEMY_WORK* pEnemy[34];
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern ULONG calcNeckDir(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);
#define Neck_Dir_ZY calcNeckDir
extern VOID RotMatrix(SVECTOR* p, MATRIX* m);
#define RotMatrix RotMatrix

#define PartsNeck(pParts) ((PARTS_NECK_FREE_WORK*)((pParts)->Free))
#define NECK_FLG_DISABLE (1UL << 0)
#define NECK_FLG_LOCK_BODY_YAW (1UL << 1)
#define NECK_FLG_CUSTOM_TARGET (1UL << 2)
#define NECK_FLG_FIXED_ANGLE (1UL << 3)
#define NECK_FLG_FREEZE_PITCH (1UL << 4)
#define NECK_FLG_PITCH_TURN_AWAY (1UL << 5)
#define NECK_FLG_YAW_TURN_AWAY (1UL << 6)
#define NECK_FLG_SCE_SPEED (1UL << 7)
#define ANGLE_180 2048
#define ANGLE_MASK 4095

/**
 * Aims an actor's neck part toward a target point with configurable yaw/pitch limits and turn-away
 * modes, then updates the part rotation matrix.
 */
void UpdatePartsNeckAim(ENEMY_WORK* pPm, SHORT Cdir_y)
{
    PARTS_W* pP_ptr;       // pPm's neck part
    PARTS_W* pEm_p_ptr;    // look-at target's neck part
    SVECTOR Rot;           // look-at rotation toward V_point, clamped per axis
    SHORT Add_dir;         // per-axis turn step
    SHORT Hani;            // per-axis turn limit, then the turn-step test value
    SHORT* pNow_rot;       // per-axis accumulated rotation (N_rot_y / N_rot_z)
    SHORT Sin_y;           // pPm's root Cdir_y
    ENEMY_WORK* pEm;       // look-at target (pPm->pEnemy_neck)
    VECTOR V_point;        // look-at point: the target's neck, or a custom point
    LONG yaw_base;         // YAW_TURN_AWAY retarget: Cdir_y + 128
    LONG yaw_offset;       // YAW_TURN_AWAY retarget: Neck_point_y - yaw_base
    LONG mirror_yaw;       // YAW_TURN_AWAY retarget: Sin_y - yaw_offset

    if (pPm->Neck_flg & NECK_FLG_DISABLE)
    {
        return;
    }

    pEm = (ENEMY_WORK*)pPm->pEnemy_neck;

    pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
    pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    Sin_y = pPm->pSin_parts_ptr->Cdir_y;

    V_point = *(VECTOR*)pEm_p_ptr->Workm.t;

    if (pPm->Neck_flg & NECK_FLG_CUSTOM_TARGET)
    {
        V_point.vy = pPm->Neck_point_y;
        V_point.vx = pPm->Neck_point_x;
        V_point.vz = pPm->Neck_point_z;

        if ((USHORT)V_point.vy == 0x8000)
        {
            pEm_p_ptr = &G.pEnemy[V_point.vx]->pSin_parts_ptr[G.pEnemy[V_point.vx]->Neck_no];

            if (V_point.vx == 0x15)
            {
                pEm_p_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
            }

            V_point = *(VECTOR*)pEm_p_ptr->Workm.t;
        }
    }

    Neck_Dir_ZY((VECTOR*)pP_ptr->Workm.t, &V_point, &Rot, Cdir_y + Sin_y);

    if (pPm->Neck_flg & NECK_FLG_FIXED_ANGLE)
    {
        Rot.vx = 0;
        Rot.vy = Sin_y + (pPm->Neck_point_y + Cdir_y);
        Rot.vz = pPm->Neck_point_z;
    }

    if (pPm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
    {
        if (pPm->Neck_point_z == 0)
        {
            pPm->Neck_point_z = 1;
            pPm->Neck_point_y = Sin_y + (PartsNeck(pP_ptr)->L_rot_y + (SHORT)(Cdir_y - 128));
        }
        Rot.vy = pPm->Neck_point_y;
    }

    if (pPm->Neck_flg & NECK_FLG_LOCK_BODY_YAW)
    {
        Rot.vy = Sin_y + (Cdir_y + pP_ptr->Cdir_y);
    }

    if (pPm->Neck_flg & NECK_FLG_FREEZE_PITCH)
    {
        Rot.vz = pP_ptr->Cdir_z;
    }

    if (pPm == pEm && !(pPm->Neck_flg & NECK_FLG_SCE_SPEED))
    {
        Rot.vy = Sin_y + (Cdir_y + pP_ptr->Cdir_y);
        Rot.vz = pP_ptr->Cdir_z;
    }

    Add_dir = PartsNeck(pP_ptr)->Add_dir_y;
    Hani = PartsNeck(pP_ptr)->L_rot_y;

    if (pPm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = PartsNeck(pP_ptr)->Sce_add_dir_y;
    }

    if (((Rot.vy - Cdir_y - Sin_y + Hani) & ANGLE_MASK) > Hani * 2)
    {
        if ((Rot.vy - Cdir_y - Sin_y) & ANGLE_180)
        {
            Rot.vy = (Cdir_y + Sin_y) - Hani;
        }
        else
        {
            Rot.vy = Hani + (Cdir_y + Sin_y);
        }
    }

    pNow_rot = &PartsNeck(pP_ptr)->N_rot_y;
    Hani = (Add_dir + (Rot.vy - (*pNow_rot + (Sin_y + (Cdir_y + pP_ptr->Cdir_y))))) & ANGLE_MASK;

    *pNow_rot -= Add_dir;
    if (!(Hani & ANGLE_180))
    {
        *pNow_rot += Add_dir << 1;
    }

    if (Hani < Add_dir * 2)
    {
        *pNow_rot = Rot.vy - (Sin_y + (Cdir_y + pP_ptr->Cdir_y));

        if (pPm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
        {
            if (--pPm->Neck_point_x == 0)
            {
                pPm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            }

            do
            {
                yaw_base = Cdir_y;
            } while (0);
            do
            {
                yaw_offset = pPm->Neck_point_y;
                yaw_base += 128;
                yaw_offset -= yaw_base;
            } while (0);
            do
            {
                mirror_yaw = Sin_y;
            } while (0);
            mirror_yaw -= yaw_offset;
            pPm->Neck_point_y = Sin_y + (Cdir_y + mirror_yaw);
        }
    }

    pP_ptr->Cdir_y += *pNow_rot;

    if (pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
    {
        if (pPm->Neck_point_z == 0)
        {
            pPm->Neck_point_z = 1;
            pPm->Neck_point_y = PartsNeck(pP_ptr)->L_rot_z;
        }
        Rot.vz = pPm->Neck_point_y;
    }

    Add_dir = PartsNeck(pP_ptr)->Add_dir_z;
    Hani = PartsNeck(pP_ptr)->L_rot_z;

    if (pPm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = PartsNeck(pP_ptr)->Sce_add_dir_z;
    }

    if (((Rot.vz + Hani) & ANGLE_MASK) > Hani * 2)
    {
        if (Rot.vz & ANGLE_180)
        {
            Rot.vz = -Hani;
        }
        else
        {
            Rot.vz = Hani;
        }
    }

    pNow_rot = &PartsNeck(pP_ptr)->N_rot_z;
    Hani = (Add_dir + (Rot.vz - (pP_ptr->Cdir_z + *pNow_rot))) & ANGLE_MASK;

    *pNow_rot -= Add_dir;
    if (!(Hani & ANGLE_180))
    {
        *pNow_rot += Add_dir << 1;
    }

    if (Hani < Add_dir * 2)
    {
        *pNow_rot = Rot.vz - pP_ptr->Cdir_z;

        if (pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
        {
            if (Rot.vz)
            {
                if (--pPm->Neck_point_x == 0)
                {
                    pPm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                }

                pPm->Neck_point_y = 0;
            }

            if ((pPm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY) && Rot.vz == 0)
            {
                pPm->Neck_point_y = PartsNeck(pP_ptr)->L_rot_z;
            }
        }
    }

    pP_ptr->Cdir_z += *pNow_rot;

    RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);

    pP_ptr->Cdir_y -= PartsNeck(pP_ptr)->N_rot_y;
    pP_ptr->Cdir_z -= *pNow_rot;
}

