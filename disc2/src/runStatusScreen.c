/* adapted from similar verified C in func_800689BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

typedef struct ITEM_WORK { UCHAR Id; UCHAR Num; UCHAR Size; UCHAR dummy; } ITEM_WORK;

typedef struct LIGHT_CUT_DATA
{
    UCHAR Mag;
    UCHAR Mode[3];
    UCHAR Col[3][3];
    UCHAR Ambient[3];
    SHORT Pos[3][3];
    USHORT L[3];
} LIGHT_CUT_DATA;

typedef struct ROOM_WORK
{
    UCHAR pad[0x2C];
    LIGHT_CUT_DATA* pLight;
} ROOM_WORK;

typedef struct
{
    UCHAR pad0[0xC4];
    UCHAR Max_item_num;
    UCHAR pad1[0xE4-0xC5];
    ULONG Weapon_mugen;
    UCHAR pad2[0x238-0xE8];
    USHORT Cut_no;
    UCHAR pad3[0x24C-0x23A];
    ULONG Scenario_flg[8];
    UCHAR pad4[0x2D4-0x26C];
    ULONG Item_flg[8];
    UCHAR pad5[0x454-0x2F4];
    ITEM_WORK Item_work[11];
} SAVE_DATA_S;

typedef struct
{
    UCHAR pad0[0x213C];
    ROOM_WORK* pRoom;
    UCHAR pad1[0x3A0A-0x2140];
    UCHAR Next_cut_no;
    UCHAR pad2[0x8400-0x3A0B];
    SAVE_DATA_S SaveData;
} GLOBAL_S;

typedef struct
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR Sub_rtn3;
    UCHAR Sub_rtn4;
    UCHAR Sub_rtn5;
    UCHAR Sub_rtn6;
    UCHAR Equip_item_no;
    UCHAR Equip_item_no_old;
    UCHAR Equip_item_id;
    UCHAR Equip_item_id_old;
    UCHAR Icursol_main;
    UCHAR Icursol_sub;
    UCHAR Mcursol0;
    UCHAR Mcursol1;
    UCHAR St_type;
    UCHAR F_sel_book;
    UCHAR F_sel_file;
    UCHAR F_page_no;
    UCHAR Itembox_tpage;
    UCHAR Fread_char;
    UCHAR Exit_flg;
    UCHAR Same_id_work_no;
    UCHAR Using_item_no;
    UCHAR File_flg;
    UCHAR Map_no;
    UCHAR Pl_chenge_flg;
    UCHAR pad0[0x40-0x1C];
    SHORT Sub_pos_x;
    SHORT Sub_pos_y;
    UCHAR pad1[0xE03-0x44];
    UCHAR Equip_pending_flg;
    UCHAR Equip_pending_no;
    UCHAR Equip_pending_id;
} STATUS_S;

extern GLOBAL_S gGpuWork;
#define G gGpuWork
extern STATUS_S gStatusWork;
#define St gStatusWork
extern LIGHT_CUT_DATA* g_savedRoomLight;
extern UCHAR g_savedCutNo;
extern UCHAR gStatusScreenBgFlag;
extern CODE_PTR g_statusScreenRoutines[5][3];
extern LIGHT_CUT_DATA g_statusScreenLight;
extern UCHAR D_800A9DE2;

void taskSuspend();
void bgSetMode();
void setPadState();
void setGeomScreen();
s32 cdReadSectors();
void loadStatusItemIcon();
s32 checkBitFlag();
void initStatusSprites();
void initStatusScreenFontSprts();
void initStatusSprites2();
void initEcgPrims();
void buildStatusSprites();
void initItemCursorSprites();
void initStatusScreenSpriteRecords();
void initStatusListSprtPrims();
void statusScreenInitSprites();
void initStatusScreenSprites();
void loadStatusScreenBackground();
void compactInventoryItems();
void taskSleep();

/**
 * Initializes and runs the status/inventory screen. Loads item graphics when the player changes, sets
 * up status UI state and lighting, then dispatches the status screen state machine until it exits.
 */
VOID runStatusScreen(VOID)
{
    register STATUS_S* status;
    register ULONG index;
    register GLOBAL_S* game;
    UCHAR* weaponEntry;

    status = &St;
    game = &G;

    taskSuspend(0);
    bgSetMode(2, 0x200808);
    setPadState(0xF01C, 0x60A);
    setGeomScreen(0xD0);
    gStatusScreenBgFlag = 0;

    if (St.Pl_chenge_flg != 0)
    {
        cdReadSectors(0xA9, 0x80198000, 0, "ITEM ALL");
        index = 10;
        do
        {
            index--;
            if (game->SaveData.Item_work[index].Size == 0x02)
            {
                loadStatusItemIcon((index >> 1) + index, (ULONG*)0x80198000 + (game->SaveData.Item_work[index].Id + 0x56) * 300);
            }
            else
            {
                loadStatusItemIcon((index >> 1) + index, (ULONG*)0x80198000 + game->SaveData.Item_work[index].Id * 300);
            }
        } while (index != 0);
        status->Pl_chenge_flg = 0;
    }

    if (checkBitFlag(G.SaveData.Item_flg, 0x3F) != 0)
    {
        G.SaveData.Max_item_num = 10;
    }

    index = 1;
    weaponEntry = &D_800A9DE2;
    do
    {
        if (checkBitFlag(&G.SaveData.Weapon_mugen, index) != 0)
        {
            *weaponEntry |= 0x10;
        }
        else
        {
            *weaponEntry &= ~0x10;
        }
        index++;
        weaponEntry += 8;
    } while (index < 0x14);

    g_savedRoomLight = (G.pRoom)->pLight;
    g_savedCutNo = (UCHAR)G.SaveData.Cut_no;
    G.SaveData.Cut_no = 0;
    G.Next_cut_no = 0;
    (G.pRoom)->pLight = &g_statusScreenLight;

    initStatusSprites();
    initStatusScreenFontSprts();
    initStatusSprites2();
    initEcgPrims();
    buildStatusSprites();
    initItemCursorSprites();
    initStatusScreenSpriteRecords();
    initStatusListSprtPrims();
    statusScreenInitSprites();
    initStatusScreenSprites();

    status->Main_rtn = 0;
    status->Sub_rtn0 = 0;
    status->Sub_rtn1 = 0;
    status->Sub_rtn2 = 0;
    status->Sub_rtn3 = 0;
    status->Sub_rtn4 = 0;
    status->Sub_rtn5 = 0;
    status->Sub_rtn6 = 0;
    status->Icursol_main = 0;
    status->Icursol_sub = 0;

    if (status->Equip_pending_flg != 0)
    {
        status->Equip_item_no_old = 0x80;
        status->Equip_item_id_old = 0;
        status->Equip_pending_flg = 0;
        status->Equip_item_no = status->Equip_pending_no;
        status->Equip_item_id = status->Equip_pending_id;
    }
    else
    {
        status->Equip_item_no_old = status->Equip_item_no;
        status->Equip_item_id_old = status->Equip_item_id;
    }

    status->Exit_flg = 1;
    status->Sub_pos_x = 0;
    status->Sub_pos_y = 0;
    loadStatusScreenBackground(0);
    compactInventoryItems();

    do
    {
        (g_statusScreenRoutines[status->St_type][status->Main_rtn])();
        taskSleep(1);
    } while (1);
}
