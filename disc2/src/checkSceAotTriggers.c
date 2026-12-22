/* identical to func_80051088 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct SCE_AOT
{
    UCHAR Id;
    UCHAR Type;
    UCHAR nFloor;
    UCHAR Super;
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
    USHORT Data[0];
} SCE_AOT;

typedef struct SCE_AOT2
{
    UCHAR Id;
    UCHAR Type;
    UCHAR nFloor;
    UCHAR Super;
    SHORT Xz[4][2];
    USHORT Data[0];
} SCE_AOT2;

typedef struct BOX
{
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
} BOX;

typedef struct VCUT { SHORT d[20]; } VCUT;

typedef struct ENEMY_WORK
{
    UCHAR pad0[0xB];
    UCHAR At_sce_no;
    UCHAR pad1[0x38 - 0xC];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    UCHAR pad2[0x76 - 0x44];
    SHORT Cdir_y;
    UCHAR pad3[0x106 - 0x78];
    UCHAR nFloor;
    UCHAR pad4[0x248 - 0x107];
} ENEMY_WORK;

typedef struct OBJ_MODEL_WORK
{
    UCHAR pad0[0x38];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    UCHAR pad1[0x1F8 - 0x44];
} OBJ_MODEL_WORK;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x204];
    SHORT F_atari;
    SHORT U_atari;
} SAVE_DATA;

typedef struct GSt
{
    UCHAR pad0[0x2148];
    ENEMY_WORK* pEm;
    UCHAR pad1[0x2370 - 0x214C];
    SCE_AOT* Sce_aot[32];
    UCHAR pad2[0x3C2C - 0x23F0];
    ENEMY_WORK* pEnemy[34];
    UCHAR pad3[0x413C - 0x3CB4];
    OBJ_MODEL_WORK Ob_model[32];
    UCHAR pad4[0x8048 - 0x803C];
    UCHAR nSce_aot;
    UCHAR pad5[0x8400 - 0x8049];
    SAVE_DATA SaveData;
} GSt;

extern GSt gGpuWork;
#define G gGpuWork
extern SCE_AOT* gCurSceAot;
extern ULONG gOldFrontHitSlot;
extern ULONG gOldUnderHitSlot;
extern ULONG (*gSceAotHandlers[])(void*);

#define pCAot gCurSceAot
#define Old_Fatari gOldFrontHitSlot
#define Old_Uatari gOldUnderHitSlot
#define Sce_at_jump_tbl gSceAotHandlers

#define SCE_SUPER_ATTACH 0x80
#define SCE_SUPER_ENEMY 0x40
#define SCE_SUPER_NO_MASK 0x3F
#define SCE_FLOOR_ANY 0x80
#define SAT_POINT4 0x80
#define SAT_UNDER 0x40
#define SAT_FRONT 0x20
#define SAT_MANUAL 0x10
#define AotType(pAot, mask) ((pAot)->Type & (mask))
#define SCE_RET_NONE 0

extern VOID rotateVectorByDir(SHORT dir, SVECTOR* p, SVECTOR* q);
extern ULONG CheckPointInVcutArea(VECTOR* p, VCUT* cp);
extern ULONG checkPointInBox(VECTOR* p, BOX* q);

/**
 * Checks an entity's current position and forward probe point against active SCE AOT regions.
 * Updates underfoot/front AOT hit slots and dispatches the matching SCE handler (auto or manual path).
 */
ULONG checkSceAotTriggers(ENEMY_WORK* entity, ULONG attribute, ULONG auto_flg)
{
    SVECTOR frontOffset;
    VECTOR frontPos;
    register ULONG hit;
    register ULONG i;
    register ULONG count;
    SHORT work[10];
    register SCE_AOT* pAot;
    ULONG j;

    frontOffset.vx = 620;
    frontOffset.vz = 0;
    rotateVectorByDir(entity->Cdir_y, &frontOffset, &frontOffset);
    frontPos.vx = frontOffset.vx + entity->Pos_x;
    frontPos.vz = frontOffset.vz + entity->Pos_z;
    G.pEm = entity;

    count = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < count)
    {
        pCAot = pAot = G.Sce_aot[j];
        j++;
        if (pAot == NULL)
        {
            continue;
        }

        Old_Fatari = G.SaveData.F_atari;
        Old_Uatari = G.SaveData.U_atari;
        i++;

        if (!AotType(pAot, attribute) || AotType(pAot, SAT_MANUAL) != auto_flg)
        {
            continue;
        }

        if (!(pAot->nFloor & SCE_FLOOR_ANY))
        {
            if (entity->nFloor != pAot->nFloor)
            {
                continue;
            }
        }

        if (pAot->Super & SCE_SUPER_ATTACH)
        {
            if (pAot->Super & SCE_SUPER_ENEMY)
            {
                work[0] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_x;
                work[1] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_z;
            }
            else
            {
                work[0] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_x;
                work[1] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_z;
            }
        }
        else
        {
            *(LONG*)work = 0;
        }

        if (AotType(pAot, SAT_POINT4))
        {
            work[2] = work[0] + ((SCE_AOT2*)pAot)->Xz[0][0];
            work[3] = work[1] + ((SCE_AOT2*)pAot)->Xz[0][1];
            work[4] = work[0] + ((SCE_AOT2*)pAot)->Xz[1][0];
            work[5] = work[1] + ((SCE_AOT2*)pAot)->Xz[1][1];
            work[6] = work[0] + ((SCE_AOT2*)pAot)->Xz[2][0];
            work[7] = work[1] + ((SCE_AOT2*)pAot)->Xz[2][1];
            work[8] = work[0] + ((SCE_AOT2*)pAot)->Xz[3][0];
            work[9] = work[1] + ((SCE_AOT2*)pAot)->Xz[3][1];
        }
        else
        {
            work[2] = work[0] + pAot->X;
            work[3] = work[1] + pAot->Z;
            work[4] = pAot->W;
            work[5] = pAot->D;
        }

        if (AotType(pAot, SAT_UNDER))
        {
            if (AotType(pAot, SAT_POINT4))
            {
                hit = CheckPointInVcutArea((VECTOR*)&entity->Pos_x, (VCUT*)work);
            }
            else
            {
                hit = checkPointInBox((VECTOR*)&entity->Pos_x, (BOX*)&work[2]);
            }
            if (hit != 0)
            {
                G.SaveData.U_atari = j - 1;
                goto hit;
            }
        }

        if (!AotType(pAot, SAT_FRONT))
        {
            continue;
        }

        if (AotType(pAot, SAT_POINT4))
        {
            hit = CheckPointInVcutArea(&frontPos, (VCUT*)work);
        }
        else
        {
            hit = checkPointInBox(&frontPos, (BOX*)&work[2]);
        }
        if (!hit)
        {
            continue;
        }

        G.SaveData.F_atari = j - 1;
hit:
        if (auto_flg)
        {
            if (!pAot->Id)
            {
                continue;
            }
            entity->At_sce_no = j - 1;
            if (AotType(pAot, SAT_POINT4))
            {
                return Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }

        entity->At_sce_no = j - 1;
        if (AotType(pAot, SAT_POINT4))
        {
            Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
        }
        else
        {
            Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }
    }
    return SCE_RET_NONE;
}
