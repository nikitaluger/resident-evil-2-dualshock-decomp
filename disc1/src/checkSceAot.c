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

extern GSt gGame;
#define G gGame
extern SCE_AOT* pCAot;
extern ULONG gSceWorkSrc0;
extern ULONG gSceWorkSrc1;
extern ULONG (*Sce_at_jump_tbl[])(void*);

#define pCAot pCAot
#define Old_Fatari gSceWorkSrc0
#define Old_Uatari gSceWorkSrc1
#define Sce_at_jump_tbl Sce_at_jump_tbl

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

extern VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q);
extern ULONG Hit_ck_point4(VECTOR* p, VCUT* cp);
extern ULONG isPointInBoxXZ(VECTOR* p, BOX* q);

/**
 * Checks scenario AOT triggers against an entity's current position and forward probe, dispatching the
 * matching AOT handler and recording front/under hit indices.
 */
ULONG checkSceAot(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg)
{
    SVECTOR Svec;
    VECTOR Vec;
    register ULONG Hit_flg;
    register ULONG i;
    register ULONG D0;
    SHORT Work[10];
    register SCE_AOT* pAot;
    ULONG j;

    Svec.vx = 620;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = Svec.vx + pEm->Pos_x;
    Vec.vz = Svec.vz + pEm->Pos_z;
    G.pEm = pEm;

    D0 = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < D0)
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
            if (pEm->nFloor != pAot->nFloor)
            {
                continue;
            }
        }

        if (pAot->Super & SCE_SUPER_ATTACH)
        {
            if (pAot->Super & SCE_SUPER_ENEMY)
            {
                Work[0] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_x;
                Work[1] = G.pEnemy[pAot->Super & SCE_SUPER_NO_MASK]->Pos_z;
            }
            else
            {
                Work[0] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_x;
                Work[1] = G.Ob_model[pAot->Super & SCE_SUPER_NO_MASK].Pos_z;
            }
        }
        else
        {
            *(LONG*)Work = 0;
        }

        if (AotType(pAot, SAT_POINT4))
        {
            Work[2] = Work[0] + ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = Work[1] + ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = Work[0] + ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = Work[1] + ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = Work[0] + ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = Work[1] + ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = Work[0] + ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = Work[1] + ((SCE_AOT2*)pAot)->Xz[3][1];
        }
        else
        {
            Work[2] = Work[0] + pAot->X;
            Work[3] = Work[1] + pAot->Z;
            Work[4] = pAot->W;
            Work[5] = pAot->D;
        }

        if (AotType(pAot, SAT_UNDER))
        {
            if (AotType(pAot, SAT_POINT4))
            {
                Hit_flg = Hit_ck_point4((VECTOR*)&pEm->Pos_x, (VCUT*)Work);
            }
            else
            {
                Hit_flg = isPointInBoxXZ((VECTOR*)&pEm->Pos_x, (BOX*)&Work[2]);
            }
            if (Hit_flg != 0)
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
            Hit_flg = Hit_ck_point4(&Vec, (VCUT*)Work);
        }
        else
        {
            Hit_flg = isPointInBoxXZ(&Vec, (BOX*)&Work[2]);
        }
        if (!Hit_flg)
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
            pEm->At_sce_no = j - 1;
            if (AotType(pAot, SAT_POINT4))
            {
                return Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }

        pEm->At_sce_no = j - 1;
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
