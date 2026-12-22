/* identical to func_8003BAF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef VOID (*CODE_PTR)();
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct AT_DATA
{
    LONG X; LONG Y; LONG Z;
    USHORT W; USHORT D;
    SHORT Ofs_x; SHORT Ofs_z; SHORT Ofs_y;
    USHORT At_w; USHORT At_d; USHORT At_h;
    SHORT Atw_x; SHORT Atw_z;
} AT_DATA;
typedef struct PARTS_W
{
    ULONG Be_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    UCHAR pad[0xAC - 0x18];
} PARTS_W;
typedef struct MODEL_WORK
{
    ULONG Attribute;
} MODEL_WORK;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR pad0[0x14 - 0xC];
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    UCHAR pad1[0x84 - 0x20];
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR pad2[0x108 - 0x106];
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    UCHAR pad3[0x154 - 0x110];
    USHORT Status_flg;
    SHORT Life;
    UCHAR pad4[0x162 - 0x158];
    SHORT Max_life;
    UCHAR pad5[0x17C - 0x164];
    ULONG* pSeq_t_ptr;
    UCHAR pad6[0x198 - 0x180];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad7[0x1DE - 0x19C];
    SHORT Parts0_pos_y;
    UCHAR pad8[0x1E8 - 0x1E0];
    ULONG nOba;
    UCHAR pad9[0x204 - 0x1EC];
    CODE_PTR pTbefore_func;
    CODE_PTR pTafter_func;
} ENEMY_WORK;
typedef struct PL_DATA_TBL
{
    INT Seq_ofs;
    INT Kan_ofs;
    INT Tmd_ofs;
    INT Tim_ofs;
} PL_DATA_TBL;
typedef struct PLAYER_WORK
{
    UCHAR pad0[0x10C];
    SHORT Water;
    UCHAR pad1[0x21C - 0x10E];
} PLAYER_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0x244];
    SHORT Change_player;
    UCHAR pad1[0x26C - 0x246];
    ULONG Common_flg[8];
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x2130];
    ULONG Random;
    ULONG* pPl_emd_top;
    ULONG* pPl_pac_top;
    UCHAR pad1[0x398C - 0x213C];
    ULONG System_flg;
    UCHAR pad2[0x3A08 - 0x3990];
    UCHAR Ctpage;
    UCHAR Cclut;
    UCHAR pad3[0x3A10 - 0x3A0A];
    PLAYER_WORK Player;
    UCHAR pad4[0x8400 - 0x3C2C];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern USHORT gSpriteCdFileNoTable[16];
#define Pld_no gSpriteCdFileNoTable
typedef struct STATUS { UCHAR pad0[8]; UCHAR Equip_item_no; UCHAR pad1[1]; UCHAR Equip_item_id; } STATUS;
extern STATUS gStatusWork;
#define St gStatusWork
extern UCHAR gPlPoisonTint;
extern ULONG (*gPlTmdPtr)[1];
extern ULONG (*gPlTmd2Ptr)[1];
extern ULONG (*gPlPacPtr)[1];
extern ULONG (*gPlPac2Ptr)[1];
#define gpPl_tmd_ptr gPlTmdPtr
#define gpPl_tmd2_ptr gPlTmd2Ptr
#define gpPl_pac_ptr gPlPacPtr
#define gpPl_pac2_ptr gPlPac2Ptr
#define PLD_LOAD_BUF ((UCHAR*)0x801BFA14)
#define PL_PACKET_BUF 0x801BFA14
#define PL_MODEL_COPY_BUF ((UCHAR*)0x801CD414)
#define CD_READ_TASK 1
#define SYS_SPAD_STACK 0x10000000UL
#define PARTS_BE_NO_DRAW 0x4000UL
#define PL_SC_ID_PL 0x80
#define PLD_00 0x00
#define PLD_02 0x02
#define PLD_0A 0x0A
#define PLD_0D 0x0D
#define PLD_0E 0x0E
#define ITEM_00 0
#define COMMON_FLG_62 62
#define STATUS_FLG_TAMA_CK 0x0001U
#define PlWeapon(pPl) ((pPl)->Type & 0xFFF)
#define SysFlag(mask) (G.System_flg & (mask))
ULONG cdReadSectors(ULONG fno, ULONG* buf, ULONG mode, UCHAR* name);
VOID loadTimImage(ULONG* pTim);
VOID drawSync(LONG mode);
VOID memCopyBytes(UCHAR* dst, UCHAR* src, INT n);
VOID setTmdTexture(LONG mode, ULONG* pTmd, LONG tpage, LONG clut);
ULONG setupEnemyPartsWork(ENEMY_WORK* pEm, ULONG work_top);
ULONG linkEnemyPartsWork(ENEMY_WORK* pEm, ULONG packet_top, ULONG* pKan_t_ptr, ULONG flg);
ULONG buildPartsVertices(ENEMY_WORK* pEm, ULONG mem_top);
ULONG buildJointVertexArrays(ENEMY_WORK* pEm, ULONG mem_top);
VOID loadPlayerWeaponModel(ENEMY_WORK* pEm);
VOID setSpadStack2(VOID);
VOID switchToSpadStack(VOID);
VOID sndSysArmsSet(INT arms_type_no);
VOID textureMoveAll(MODEL_WORK* pMw, LONG tex_page, LONG mvmu, LONG clut_plus);
ULONG checkBitFlag(ULONG* p, ULONG x);
ULONG checkItemAvailable(ULONG id);
VOID updateAimLimb();
VOID maybeRenderPlayerJointPart();
/**
 * Loads the player's PLD model data from CD and initializes model pointers, parts work, collision,
 * weapon, and per-character runtime state.
 */
VOID loadPlayerModel(ENEMY_WORK* pEm)
{
    INT tbl_ofs;                        // PL_DATA_TBL offset in the PLD file
    INT kan_ofs;                        // Kan table offset
    INT Tim_ofs;                        // offset of the TIM block; everything before it is copied to Cd_top
    ULONG* pTmd_top;                    // TMD header; pTmd and pTmd2 are 3 and 10 words in
    PARTS_W* pParts;
    ULONG ck_res;                       // Flg_ck result
    UCHAR* Jh_top;                      // Jh work area, Ids 14 and 10 only
    UCHAR* Mem = PLD_LOAD_BUF;          // load buffer: word table, then data
    UCHAR* Cd_top = PL_MODEL_COPY_BUF;  // copy of the buffer, used as the data base
    PL_DATA_TBL* pTbl;                  // section-offset table at the head of the PLD file

    cdReadSectors((UINT)Pld_no[pEm->Id], (ULONG*)PLD_LOAD_BUF, CD_READ_TASK, (UCHAR*)"PLD");
    tbl_ofs = *(INT*)PLD_LOAD_BUF;
    pTbl = (PL_DATA_TBL*)(Mem + tbl_ofs);
    pEm->pSeq_t_ptr = (ULONG*)(Cd_top + pTbl->Seq_ofs);
    kan_ofs = pTbl->Kan_ofs;
    pEm->Clut = 1;
    pEm->Tpage = 0x17;
    pEm->pKan_t_ptr = (ULONG*)(Cd_top + kan_ofs);
    pEm->pTmd = (ULONG*)(Cd_top + pTbl->Tmd_ofs);
    G.Cclut = 1;
    G.Ctpage = 0x17;
    loadTimImage((ULONG*)(Mem + pTbl->Tim_ofs));
    drawSync(0);
    memCopyBytes(Cd_top, Mem, pTbl->Tim_ofs);
    setTmdTexture(1, pEm->pTmd, 0x17, 1);
    pTmd_top = pEm->pTmd;
    pEm->pTmd = pTmd_top + 3;
    pEm->pTmd2 = pTmd_top + 10;
    // Ids 14 and 10 reserve 0x2800 bytes of Jh work ahead of the parts work
    Tim_ofs = pTbl->Tim_ofs;
    Mem = Cd_top + Tim_ofs;
    if ((pEm->Id == PLD_0E) || (pEm->Id == PLD_0A))
    {
        Jh_top = Mem;
        Mem += 0x2800;
    }
    G.pPl_emd_top = (ULONG*)setupEnemyPartsWork(pEm, (ULONG)Mem);
    Mem = (UCHAR*)linkEnemyPartsWork(pEm, PL_PACKET_BUF, pEm->pKan_t_ptr, 1);
    if (pEm->Id == PLD_0E)
    {
        buildPartsVertices(pEm, (ULONG)Jh_top);
    }
    if (pEm->Id == PLD_0A)
    {
        buildJointVertexArrays(pEm, (ULONG)Jh_top);
    }
    G.pPl_pac_top = (ULONG*)Mem;
    G.Random = 0xD2706CA4;
    pParts = pEm->pSin_parts_ptr;
    gpPl_tmd_ptr = (ULONG (*)[1])pParts[0xB].pTmd;
    gpPl_tmd2_ptr = (ULONG (*)[1])pParts[0xB].pTmd2;
    gpPl_pac_ptr = (ULONG (*)[1])pParts[0xB].pPacket;
    gpPl_pac2_ptr = (ULONG (*)[1])pParts[0xB].pPacket2;
    pEm->Max_life = 200;
    if (pEm->Id == PLD_0D)
    {
        pEm->Max_life = 400;
    }
    pEm->Status_flg = 0;
    pEm->Parts0_pos_y = 4096;
    if (St.Equip_item_no != 0x80)
    {
        pEm->Type = (USHORT)St.Equip_item_id;
    }
    else
    {
        pEm->Type = ITEM_00;
    }
    loadPlayerWeaponModel(pEm);
    pEm->Sc_id = PL_SC_ID_PL;
    G.SaveData.Change_player = (SHORT)pEm->Id;
    G.Player.Water = 0;
    if (SysFlag(SYS_SPAD_STACK))
    {
        setSpadStack2();
        sndSysArmsSet(PlWeapon(pEm));
        switchToSpadStack();
    }
    else
    {
        sndSysArmsSet(PlWeapon(pEm));
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1530;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;
    pEm->pTbefore_func = updateAimLimb;
    pEm->pTafter_func = maybeRenderPlayerJointPart;
    if ((pEm->Id == PLD_0E) || (pEm->Id == PLD_0A))
    {
        pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_DRAW;
    }
    gPlPoisonTint = 0;
    if (((pEm->Id == PLD_00) || (pEm->Id == PLD_02)) && (ck_res = checkBitFlag(G.SaveData.Common_flg, COMMON_FLG_62), ck_res != 0))
    {
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
    }
    ck_res = checkItemAvailable(PlWeapon(pEm));
    if (ck_res != 0)
    {
        pEm->Status_flg |= STATUS_FLG_TAMA_CK;
    }
    return;
}
