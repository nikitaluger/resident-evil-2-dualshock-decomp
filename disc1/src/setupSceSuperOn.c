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
extern GLOBAL gGame;
#define G gGame
extern MATRIX gIdentityMatrix;
#define gIdentityMatrix gIdentityMatrix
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
VOID CompM(MATRIX*, MATRIX*, MATRIX*);
SVECTOR* func_8008DBA4(MATRIX*, SVECTOR*, SVECTOR*);
VOID calcVectorRotation(SVECTOR*, SVECTOR*);
/**
 * Runs one SUPER_ON task record: picks the parent matrix (world, player, enemy or object model),
 * builds the record's local translation/rotation, composes them, then writes the resulting world
 * position and facing direction into the task's work area and advances the record pointer.
 */
ULONG setupSceSuperOn(SCE_TASK* pTask)
{
    UCHAR parentPartNo;     // parent part number; bit 7: a sub-part
    UINT parentKind;     // parent type (bits 6-7), parent number (bits 0-5)
    MATRIX* parentMatrix;
    ENEMY_WORK* pEnemyWork;
    UCHAR* pRecord;
    LONG recX;      // record fields
    LONG recY;
    LONG recZ;
    MATRIX localMatrix;   // built from the record offset and rotation
    MATRIX worldMatrix; // Loc_mtx composed with the parent matrix
    SVECTOR rotVector;    // record rotation, then the +X unit direction
    SVECTOR worldDir;    // direction in world space

    pRecord = pTask->Data;
    parentKind = (UINT)pRecord[2];
    parentPartNo = pRecord[3];
    switch (parentKind & ON_KIND_MASK)
    {
    case ON_WORLD:
        parentMatrix = &gIdentityMatrix;
        break;
    case ON_PL:
        if ((parentPartNo & ON_PARTS) != 0)
        {
            parentMatrix = (MATRIX*)&G.Player.pSin_parts_ptr[parentPartNo & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            parentMatrix = (MATRIX*)G.Player.M;
        }
        break;
    case ON_EM:
        if ((parentPartNo & ON_PARTS) != 0)
        {
            pEnemyWork = G.pEnemy[parentKind - ON_EM];
            parentMatrix = (MATRIX*)&pEnemyWork->pSin_parts_ptr[parentPartNo & ON_PARTS_NO_MASK].Workm;
        }
        else
        {
            parentMatrix = (MATRIX*)&G.pEnemy[parentKind - ON_EM]->M;
        }
        break;
    case ON_OM:
        parentMatrix = &G.Ob_model[parentKind - ON_OM].Workm;
        break;
    }
    recX = ((SUPER_ON*)pRecord)->Mat_x;
    recY = ((SUPER_ON*)pRecord)->Mat_y;
    recZ = ((SUPER_ON*)pRecord)->Mat_z;
    localMatrix.t[0] = recX;
    localMatrix.t[1] = recY;
    localMatrix.t[2] = recZ;
    recX = ((SUPER_ON*)pRecord)->Rot_x;
    recY = ((SUPER_ON*)pRecord)->Rot_y;
    recZ = ((SUPER_ON*)pRecord)->Rot_z;
    rotVector.vx = recX;
    rotVector.vy = recY;
    rotVector.vz = recZ;
    RotMatrix(&rotVector, (MATRIX*)&localMatrix);
    CompM(parentMatrix, &localMatrix, &worldMatrix);
    pEnemyWork = pTask->pWork;
    pEnemyWork->Pos_x = worldMatrix.t[0];
    pEnemyWork->Pos_y = worldMatrix.t[1];
    pEnemyWork->Pos_z = worldMatrix.t[2];
    rotVector.vx = 1000;
    rotVector.vy = 0;
    rotVector.vz = 0;
    func_8008DBA4((MATRIX*)&worldMatrix, &rotVector, (SVECTOR*)&worldDir);
    calcVectorRotation(&worldDir, (SVECTOR*)&rotVector);
    pEnemyWork->Cdir_x = rotVector.vx;
    pEnemyWork->Cdir_y = rotVector.vy;
    pEnemyWork->Cdir_z = rotVector.vz + ANGLE_90;
    pTask->Data = pRecord + sizeof(SUPER_ON);
    return SCE_RET_NEXT;
}
