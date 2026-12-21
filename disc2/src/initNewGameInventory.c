/* adapted from similar verified C in func_80068068 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

typedef struct ITEM_WORK
{
    UCHAR Id;
    UCHAR Num;
    UCHAR Size;
    UCHAR dummy;
} ITEM_WORK;

typedef struct SAVE_DATA_ABS
{
    UCHAR pad0[0xC4];
    UCHAR Max_item_num;
    UCHAR pad1[0xE4 - 0xC5];
    ULONG Weapon_mugen;
    UCHAR pad2[0x240 - 0xE8];
    SHORT Player_life;
    SHORT Sce_timer;
    UCHAR pad3[0x26C - 0x244];
    ULONG Common_flg[8];
    UCHAR pad4[0x454 - 0x28C];
    ITEM_WORK Item_work[11];
    ITEM_WORK Item_boxwork[64];
    UCHAR File_tag_bk[24];
} SAVE_DATA_ABS;

typedef struct PLAYER_ST
{
    UCHAR pad0[8];
    UCHAR Id;
} PLAYER_ST;

typedef struct GLOBAL
{
    UCHAR pad0[0x398C];
    ULONG System_flg;
    UCHAR pad1[0x39F0 - 0x3990];
    ULONG Status_flg;
    UCHAR pad2[0x3A10 - 0x39F4];
    PLAYER_ST Player;
    UCHAR pad3[0x8400 - (0x3A10 + sizeof(PLAYER_ST))];
    SAVE_DATA_ABS SaveData;
} GLOBAL;

typedef struct STATUS
{
    UCHAR pad0[8];
    UCHAR Equip_item_no;
    UCHAR Equip_item_no_old;
    UCHAR Equip_item_id;
} STATUS;

typedef struct MEMO_ST { SHORT Page_max; } MEMO_ST;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
extern MEMO_ST D_800AA160;
#define Memo(n) D_800AA160

#define SysFlag(m) ((G.System_flg & (m)) != 0)
#define StatFlag(m) ((G.Status_flg & (m)) != 0)
#define Inventory(i) (G.SaveData.Item_work[(i)])
extern VOID setBitFlag(ULONG* p, ULONG n);
extern VOID clearBitFlag(ULONG* p, ULONG n);
#define Flg_on(p, n) setBitFlag((p), (n))
#define Flg_off(p, n) clearBitFlag((p), (n))

#define SYS_ARRANGE (1UL << 19)
#define SYS_ENDING (1UL << 21)
#define SYS_EX_BATTLE (1UL << 24)
#define STAT_EASY_MODE (1UL << 26)
#define STAT_SCENARIO_B (1UL << 30)
#define STAT_PLAYER (1UL << 31)
#define COMMON_FLG_126 126
#define PLD_0C 12
#define PLD_0D 13
#define EX_PL_LEON 0
#define EX_PL_CLAIRE 1
#define EX_PL_ADA 2
#define EX_PL_CHRIS 3
#define INIT_ITEM_ROWS 11
#define INIT_ITEM_SET_NUM 8
#define INIT_ITEM_LEON (0 * INIT_ITEM_ROWS)
#define INIT_ITEM_CLAIRE (1 * INIT_ITEM_ROWS)
#define INIT_ITEM_HUNK (2 * INIT_ITEM_ROWS)
#define INIT_ITEM_TOFU (3 * INIT_ITEM_ROWS)
#define INIT_ITEM_EX_LEON (4 * INIT_ITEM_ROWS)
#define INIT_ITEM_EX_CLAIRE (5 * INIT_ITEM_ROWS)
#define INIT_ITEM_EX_ADA (6 * INIT_ITEM_ROWS)
#define INIT_ITEM_EX_CHRIS (7 * INIT_ITEM_ROWS)
#define FILE_TAG_NUM 24
#define FILE_TAG_NONE 0xFF
#define FILE_NO_ROOKIE_1 24

/**
 * Initializes the player's starting inventory, equipped weapon, item box, and new-game save flags
 * based on game mode and selected character.
 */
VOID initNewGameInventory(VOID)
{
    // starting items: INIT_ITEM_ROWS rows of {Id, Num, Size} per set, indexed INIT_ITEM_* + slot
    static UCHAR init_item_tbl[INIT_ITEM_SET_NUM * INIT_ITEM_ROWS][3] =
    {
        // Leon
        { 2, 0x12, 0x00 },   // 0 //
        { 1, 0x01, 0x00 },   // 1 //
        { 0, 0x00, 0x00 },   // 2 //
        { 0, 0x00, 0x00 },   // 3 //
        { 0, 0x00, 0x00 },   // 4 //
        { 0, 0x00, 0x00 },   // 5 //
        { 0, 0x00, 0x00 },   // 6 //
        { 0, 0x00, 0x00 },   // 7 //
        { 0, 0x00, 0x00 },   // 8 //
        { 0, 0x00, 0x00 },   // 9 //
        { 47, 0x01, 0x00 },   // 10 //
        // Claire
        { 3, 0x0D, 0x00 },   // 11 //
        { 1, 0x01, 0x00 },   // 12 //
        { 0, 0x00, 0x00 },   // 13 //
        { 0, 0x00, 0x00 },   // 14 //
        { 0, 0x00, 0x00 },   // 15 //
        { 0, 0x00, 0x00 },   // 16 //
        { 0, 0x00, 0x00 },   // 17 //
        { 0, 0x00, 0x00 },   // 18 //
        { 0, 0x00, 0x00 },   // 19 //
        { 0, 0x00, 0x00 },   // 20 //
        { 48, 0x01, 0x00 },   // 21 //
        // Hunk
        { 2, 0x12, 0x00 },   // 22 //
        { 7, 0x05, 0x00 },   // 23 //
        { 5, 0x08, 0x00 },   // 24 //
        { 20, 0x96, 0x00 },   // 25 //
        { 21, 0x0F, 0x00 },   // 26 //
        { 22, 0x08, 0x00 },   // 27 //
        { 43, 0x01, 0x00 },   // 28 //
        { 43, 0x01, 0x00 },   // 29 //
        { 0, 0x00, 0x00 },   // 30 //
        { 0, 0x00, 0x00 },   // 31 //
        { 82, 0x01, 0x00 },   // 32 //
        // ToFu
        { 1, 0x01, 0x00 },   // 33 //
        { 38, 0x01, 0x00 },   // 34 //
        { 38, 0x01, 0x00 },   // 35 //
        { 40, 0x01, 0x00 },   // 36 //
        { 0, 0x00, 0x00 },   // 37 //
        { 0, 0x00, 0x00 },   // 38 //
        { 0, 0x00, 0x00 },   // 39 //
        { 0, 0x00, 0x00 },   // 40 //
        { 0, 0x00, 0x00 },   // 41 //
        { 0, 0x00, 0x00 },   // 42 //
        { 82, 0x01, 0x00 },   // 43 //
        // Leon extra mode
        { 2, 0x12, 0x00 },   // 44 //
        { 7, 0x05, 0x00 },   // 45 //
        { 5, 0x08, 0x00 },   // 46 //
        { 30, 0xFF, 0x00 },   // 47 //
        { 35, 0x01, 0x00 },   // 48 //
        { 40, 0x01, 0x00 },   // 49 //
        { 0, 0x00, 0x00 },   // 50 //
        { 0, 0x00, 0x00 },   // 51 //
        { 0, 0x00, 0x00 },   // 52 //
        { 0, 0x00, 0x00 },   // 53 //
        { 47, 0x01, 0x00 },   // 54 //
        // Claire extra mode
        { 9, 0x06, 0x00 },   // 55 //
        { 25, 0x06, 0x00 },   // 56 //
        { 26, 0x06, 0x00 },   // 57 //
        { 30, 0xFF, 0x00 },   // 58 //
        { 35, 0x01, 0x00 },   // 59 //
        { 40, 0x01, 0x00 },   // 60 //
        { 0, 0x00, 0x00 },   // 61 //
        { 0, 0x00, 0x00 },   // 62 //
        { 0, 0x00, 0x00 },   // 63 //
        { 0, 0x00, 0x00 },   // 64 //
        { 48, 0x01, 0x00 },   // 65 //
        // Ada extra mode
        { 15, 0x64, 0x01 },   // 66 //
        { 15, 0x64, 0x02 },   // 67 //
        { 13, 0x06, 0x00 },   // 68 //
        { 30, 0xFF, 0x00 },   // 69 //
        { 12, 0x12, 0x00 },   // 70 //
        { 46, 0x01, 0x00 },   // 71 //
        { 0, 0x00, 0x00 },   // 72 //
        { 0, 0x00, 0x00 },   // 73 //
        { 0, 0x00, 0x00 },   // 74 //
        { 0, 0x00, 0x00 },   // 75 //
        { 87, 0x01, 0x00 },   // 76 //
        // Chris extra mode
        { 17, 0x05, 0x01 },   // 77 //
        { 17, 0x05, 0x02 },   // 78 //
        { 8, 0x07, 0x00 },   // 79 //
        { 30, 0xFF, 0x00 },   // 80 //
        { 19, 0x0F, 0x00 },   // 81 //
        { 35, 0x01, 0x00 },   // 82 //
        { 0, 0x00, 0x00 },   // 83 //
        { 0, 0x00, 0x00 },   // 84 //
        { 0, 0x00, 0x00 },   // 85 //
        { 0, 0x00, 0x00 },   // 86 //
        { 47, 0x01, 0x00 }    // 87 //
    };

    register STATUS* pSt;
    register ITEM_WORK* i_work;     // slots being filled: Item_work, then Item_boxwork
    register ULONG i;               // slot countdown
    register ULONG tblBase;         // first row of init_item_tbl for the set

    i_work = G.SaveData.Item_work;
    i = INIT_ITEM_ROWS;
    tblBase = INIT_ITEM_LEON;
    pSt = &St;

    // set: Extreme Battle by Player_life, else by STAT_PLAYER and Player.Id
    if (SysFlag(SYS_EX_BATTLE))
    {
        switch (G.SaveData.Player_life)
        {
        case EX_PL_LEON:
            tblBase = INIT_ITEM_EX_LEON;
            break;
        case EX_PL_CLAIRE:
            tblBase = INIT_ITEM_EX_CLAIRE;
            break;
        case EX_PL_ADA:
            tblBase = INIT_ITEM_EX_ADA;
            break;
        case EX_PL_CHRIS:
            tblBase = INIT_ITEM_EX_CHRIS;
            break;
        }
    }
    else
    {
        tblBase = StatFlag(STAT_PLAYER) ? INIT_ITEM_CLAIRE : INIT_ITEM_LEON;
        if (G.Player.Id == PLD_0C)
        {
            tblBase = INIT_ITEM_HUNK;
        }
        if (G.Player.Id == PLD_0D)
        {
            tblBase = INIT_ITEM_TOFU;
        }
    }

    do
    {
        i--;
        i_work[i].Id = init_item_tbl[i + tblBase][0];
        i_work[i].Num = init_item_tbl[i + tblBase][1];
        i_work[i].Size = init_item_tbl[i + tblBase][2];
    } while (i);

    pSt->Equip_item_id = init_item_tbl[tblBase][0];
    pSt->Equip_item_no = 0;

    if (SysFlag(SYS_EX_BATTLE))
    {
        if (G.SaveData.Player_life >= EX_PL_ADA)
        {
            pSt->Equip_item_id = init_item_tbl[tblBase + 2][0];
            pSt->Equip_item_no = 2;
        }
        // Extreme Battle count of item slot 3, by Sce_timer
        switch (G.SaveData.Sce_timer)
        {
        case 1:
        default:
            i_work[3].Num = 5;
            break;
        case 2:
            i_work[3].Num = 3;
            break;
        case 3:
            i_work[3].Num = 1;
        }
    }

    if (SysFlag(SYS_ARRANGE))
    {
        i_work[0].Id = 15;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 1;
        i_work[1].Id = 15;
        i_work[1].Num = 0xFF;
        i_work[1].Size = 2;
        pSt->Equip_item_id = 15;
        pSt->Equip_item_no = 0;
    }

    // from here on i_work indexes the item box
    i = 64;
    i_work = G.SaveData.Item_boxwork;
    do
    {
        i--;
        i_work[i].Id = 0;
        i_work[i].Num = 0;
        i_work[i].Size = 0;
    } while (i);

    G.SaveData.Max_item_num = 8;
    G.SaveData.Weapon_mugen = 0;
    Flg_on(&G.SaveData.Weapon_mugen, 18);
    Flg_off(G.SaveData.Common_flg, COMMON_FLG_126);

    i = FILE_TAG_NUM;
    do
    {
        i--;
        G.SaveData.File_tag_bk[i] = FILE_TAG_NONE;
    } while (i);

    if (SysFlag(SYS_EX_BATTLE))
    {
        i_work[2].Id = 1;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
    }

    // easy mode: a rookie file in the file list (SYS_ENDING and STAT_SCENARIO_B clear), 20 x 120 in slot 3,
    // 35 in box slots 1..3
    if (StatFlag(STAT_EASY_MODE))
    {
        if (!SysFlag(SYS_ENDING) && !StatFlag(STAT_SCENARIO_B))
        {
#ifdef DISC2
            Memo(FILE_NO_ROOKIE_2).Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_2;
#else
            Memo(FILE_NO_ROOKIE_1).Page_max = 0x0001;
            G.SaveData.File_tag_bk[0] = FILE_NO_ROOKIE_1;
#endif
        }
        Inventory(3).Id = 20;
        Inventory(3).Num = 120;
        Inventory(3).Size = 0;
        i_work[1].Id = 35;
        i_work[1].Num = 1;
        i_work[1].Size = 0;
        i_work[2].Id = 35;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
        i_work[3].Id = 35;
        i_work[3].Num = 1;
        i_work[3].Size = 0;
    }

    if (SysFlag(SYS_ARRANGE))
    {
        Inventory(3).Id = 0;
        Inventory(3).Num = 0;
        Inventory(3).Size = 0;
        i_work[0].Id = 18;
        i_work[0].Num = 0xFF;
        i_work[0].Size = 3;
        i_work[4].Id = 17;
        i_work[4].Num = 0xFF;
        i_work[4].Size = 3;
        i_work[5].Id = 1;
        i_work[5].Num = 1;
        i_work[5].Size = 0;
        if (StatFlag(STAT_PLAYER))
        {
            i_work[6].Id = 3;
            i_work[6].Num = 13;
            i_work[6].Size = 0;
        }
        else
        {
            i_work[6].Id = 2;
            i_work[6].Num = 18;
            i_work[6].Size = 0;
        }
        i_work[7].Id = 20;
        i_work[7].Num = 120;
        i_work[7].Size = 0;
    }
}

