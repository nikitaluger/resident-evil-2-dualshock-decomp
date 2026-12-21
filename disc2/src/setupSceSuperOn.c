/* identical to func_80055680 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define SCE_RET_NEXT 1
#define ON_KIND_MASK 0xC0
#define ON_WORLD 0x00
#define ON_PL 0x40
#define ON_EM 0x80
#define ON_OM 0xC0
#define ON_PARTS 0x80
#define ON_PARTS_NO_MASK 0x7F
#define ANGLE_90 0x400
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct PARTS_W
{
    UCHAR pad[0x48];
    MATRIX Workm;
    UCHAR rest[0xAC - 0x48 - 0x20];
} PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[0x24];
    SHORT M[3][3];
    UCHAR pad1[0x38 - 0x36];
    LONG Pos_x, Pos_y, Pos_z;
    UCHAR pad2[0x74 - 0x44];
    SHORT Cdir_x, Cdir_y, Cdir_z;
    UCHAR pad3[0x198 - 0x7A];
    PARTS_W* pSin_parts_ptr;
    UCHAR rest[4];
} ENEMY_WORK;
typedef struct OBJ_MODEL_WORK
{
    UCHAR pad[0x54];
    MATRIX Workm;
    UCHAR rest[0x1F8 - 0x54 - 0x20];
} OBJ_MODEL_WORK;
typedef struct PLAYER_WORK
{
    SHORT M[3][3];
    UCHAR pad[0x174 - 0x12];
    PARTS_W* pSin_parts_ptr;
} PLAYER_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x3A34];
    PLAYER_WORK Player;
    UCHAR pad1[0x3C2C - (0x3A34 + sizeof(PLAYER_WORK))];
    ENEMY_WORK* pEnemy[34];
    UCHAR pad2[0x413C - (0x3C2C + 34*4)];
    OBJ_MODEL_WORK Ob_model[32];
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
typedef struct SCE_TASK
{
    UCHAR pad[0x1C];
    UCHAR* Data;
    UCHAR pad2[0x154 - 0x20];
    ENEMY_WORK* pWork;
} SCE_TASK;
typedef struct SUPER_ON
{
    UCHAR Opcode;
    UCHAR Nop;
    UCHAR Work_type;
    UCHAR Work_no;
    SHORT Mat_x;
    SHORT Mat_y;
    SHORT Mat_z;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
} SUPER_ON;
MATRIX* RotMatrix(SVECTOR*, MATRIX*);
VOID ComposeMatrix(MATRIX*, MATRIX*, MATRIX*);
SVECTOR* ApplyMatrix(MATRIX*, SVECTOR*, SVECTOR*);
VOID dirToRotation(SVECTOR*, SVECTOR*);
/**
 * Handles one SUPER_ON script record. It picks the parent matrix for the referenced
 * world/player/enemy/object-model part, builds the local matrix from the record's offset and rotation,
 * composes the two, and writes the resulting world position and facing direction into the task's enemy
 * work. It then advances the task data pointer to the next record and returns SCE_RET_NEXT.
 */
ULONG setupSceSuperOn(SCE_TASK* pSce)
{
    UCHAR Sup_no;     // parent part number; bit 7: a sub-part
    UINT Sup_val;     // parent type (bits 6-7), parent number (bits 0-5)
    MATRIX* pMat;
    ENEMY_WORK* pEm;
    UCHAR* pData;
    LONG Work_a;      // record fields
    LONG Work_b;
    LONG Work_c;
    MATRIX Loc_mtx;   // built from the record offset and rotation
    MATRIX World_mtx; // Loc_mtx composed with the parent matrix
    SVECTOR Rot_v;    // record rotation, then the +X unit direction
    SVECTOR Dir_w;    // direction in world space

    pData = pSce->Data;
    Sup_val = (UINT)pData[2];
    Sup_no = pData[3];
    switch (Sup_val & ON_KIND_MASK)
    {
    case ON_WORLD:
        pMat = &GsIDMATRIX;
        break;
    case ON_PL:
        if ((Sup_no & ON_PARTS) != 0)
        {
            pMat = (MATRIX*)&G.Player.pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            pMat = (MATRIX*)G.Player.M;
        }
        break;
    case ON_EM:
        if ((Sup_no & ON_PARTS) != 0)
        {
            pEm = G.pEnemy[Sup_val - ON_EM];
            pMat = (MATRIX*)&pEm->pSin_parts_ptr[Sup_no & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            pMat = (MATRIX*)&G.pEnemy[Sup_val - ON_EM]->M;
        }
        break;
    case ON_OM:
        pMat = &G.Ob_model[Sup_val - ON_OM].Workm;
        break;
    }
    Work_a = ((SUPER_ON*)pData)->Mat_x;
    Work_b = ((SUPER_ON*)pData)->Mat_y;
    Work_c = ((SUPER_ON*)pData)->Mat_z;
    Loc_mtx.t[0] = Work_a;
    Loc_mtx.t[1] = Work_b;
    Loc_mtx.t[2] = Work_c;
    Work_a = ((SUPER_ON*)pData)->Rot_x;
    Work_b = ((SUPER_ON*)pData)->Rot_y;
    Work_c = ((SUPER_ON*)pData)->Rot_z;
    Rot_v.vx = Work_a;
    Rot_v.vy = Work_b;
    Rot_v.vz = Work_c;
    RotMatrix(&Rot_v, (MATRIX*)&Loc_mtx);
    ComposeMatrix(pMat, &Loc_mtx, &World_mtx);
    pEm = pSce->pWork;
    pEm->Pos_x = World_mtx.t[0];
    pEm->Pos_y = World_mtx.t[1];
    pEm->Pos_z = World_mtx.t[2];
    Rot_v.vx = 1000;
    Rot_v.vy = 0;
    Rot_v.vz = 0;
    ApplyMatrix((MATRIX*)&World_mtx, &Rot_v, (SVECTOR*)&Dir_w);
    dirToRotation(&Dir_w, (SVECTOR*)&Rot_v);
    pEm->Cdir_x = Rot_v.vx;
    pEm->Cdir_y = Rot_v.vy;
    pEm->Cdir_z = Rot_v.vz + ANGLE_90;
    pSce->Data = pData + sizeof(SUPER_ON);
    return SCE_RET_NEXT;
}
