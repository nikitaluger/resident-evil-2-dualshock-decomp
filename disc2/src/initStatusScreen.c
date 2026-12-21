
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

typedef struct ITEM_WORK { UCHAR Id; UCHAR Num; UCHAR Size; UCHAR dummy; } ITEM_WORK;

typedef struct DR_MODE { ULONG tag; ULONG code[2]; } DR_MODE;

typedef struct MAP_DATA
{
    UCHAR U;
    UCHAR V;
    UCHAR W;
    UCHAR H;
    SHORT C_pos_x;
    SHORT C_pos_y;
    SHORT B_pos_x;
    SHORT B_pos_y;
    UCHAR Map_flg;
    UCHAR Change_flag;
    UCHAR Pl0_flg;
    UCHAR Pl1_flg;
} MAP_DATA;

typedef struct MAP_STAGE_INFO
{
    MAP_DATA* pMap_data;
    UCHAR Room_num;
    UCHAR Map;
    USHORT File_no;
} MAP_STAGE_INFO;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x20E];
    UCHAR Key_idx;
    UCHAR pad1[0x228 - 0x20F];
    ULONG Weapon_mugen;
    UCHAR pad2[0x384 - 0x22C];
    SHORT Player_life;
    UCHAR pad3[0x47C - 0x386];
    ULONG Map_c_flg;
    UCHAR pad4[0x598 - 0x480];
    ITEM_WORK Item_work[11];
} SAVE_DATA;

typedef struct PLAYER_ST
{
    UCHAR pad0[8];
    UCHAR Id;
    UCHAR pad1[0x38 - 0x09];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    UCHAR pad2[0x76 - 0x44];
    SHORT Cdir_y;
    UCHAR pad3[0x154 - 0x78];
    USHORT Status_flg;
    UCHAR pad4[0x21C - 0x156];
} PLAYER_ST;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
    UCHAR pad1[0x398C - 0x23F9];
    ULONG System_flg;
    UCHAR pad1b[0x39F0 - 0x3990];
    ULONG Status_flg;
    UCHAR pad2[0x3A08 - 0x39F4];
    UCHAR Ctpage;
    UCHAR Cclut;
    UCHAR pad2b[0x3A10 - 0x3A0A];
    PLAYER_ST Player;
    UCHAR pad3[0x82BC - (0x3A10 + sizeof(PLAYER_ST))];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct STATUS
{
    UCHAR Main_rtn, Sub_rtn0, Sub_rtn1, Sub_rtn2, Sub_rtn3, Sub_rtn4, Sub_rtn5, Sub_rtn6;
    UCHAR Equip_item_no, Equip_item_no_old, Equip_item_id, Equip_item_id_old;
    UCHAR Icursol_main, Icursol_sub, Mcursol0, Mcursol1;
    UCHAR St_type;
    UCHAR pad0[0x1A - 0x11];
    UCHAR Map_no;
    UCHAR Pl_chenge_flg;
    UCHAR pad1[0x2C - 0x1C];
    SHORT Machinegun_trg;
    UCHAR pad2[0x54 - 0x2E];
    SHORT Map_pos_x;
    SHORT Map_pos_y;
    SHORT Map_offset_x;
    SHORT Map_offset_y;
    UCHAR pad3[0xE00 - 0x5C];
    USHORT Add_life;
    UCHAR dm00;
    UCHAR Equip_pending_flg;
    UCHAR Equip_pending_no;
    UCHAR Equip_pending_id;
    UCHAR Unknown_e06[2];
    DR_MODE Dmode[24][2];
} STATUS;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
extern MAP_STAGE_INFO D_800AA9F4[];
#define Map(no) D_800AA9F4[(no)]

extern UCHAR D_80011B14[];
extern UCHAR D_80011B18[];
extern UCHAR D_80011B1C[];

extern ULONG cdReadSectors(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);
#define Cd_read cdReadSectors
extern VOID loadTimImage(ULONG* pTim_Adr);
#define Mapping_tim loadTimImage
extern VOID loadStatusItemIcon(ULONG set_no, ULONG* data_addr);
#define Pix_trans loadStatusItemIcon
extern VOID setDrawMode(DR_MODE* p, ULONG a, ULONG b, ULONG tpage, VOID* p2);
#define SetDrawMode setDrawMode
extern VOID setBitFlag(ULONG* p, ULONG x);
#define Flg_on setBitFlag

#define CTPAGE(g) (*(USHORT*)&(g).Ctpage)
#define CLUT_PAGE(tpage, clut) ((tpage) | ((clut) << 8))
#define SetTexturePage(tpage, clut) (CTPAGE(G) = CLUT_PAGE(tpage, clut))
#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define Inventory(i) (G.SaveData.Item_work[(i)])

#define ST0_TIM 210
#define ST1_TIM 211
#define ST1__TIM 212
#define ITEMALL_PIX 169
#define ST_IMG_BUF ((ULONG*)0x80198000)
#define ST_TIM_BUF2 ((ULONG*)0x801A8820)
#define CD_READ_VSYNC 0
#define SYS_EX_BATTLE (1UL << 24)
#define SYS_ENDING (1UL << 21)
#define STAT_4TH_SURVIVOR (1UL << 25)
#define STAT_SCENARIO_B (1UL << 30)
#define STATUS_FLG_TAMA_CK (1U << 0)
#define MUGEN_MANUAL_AIM_NO 31
#define KEY_TYPE_C 2
#define ST_TYPE_MAIN 0
#define ST_PHASE_INIT 0
#define ST_FADE_SET 0
#define ST_STATE_CLEAR 0
#define MAP_C_FLG_30B 4
#define MAP_C_FLG_10A 1
#define EX_PL_LEON 0
#define EX_PL_CLAIRE 1
#define EX_PL_ADA 2
#define EX_PL_CHRIS 3
/**
 * Initializes the status/inventory screen: loads the character and item TIM images, sets the texture
 * pages and draw modes, uploads the item icons, and resets the status work (return phases, pending
 * equip, cursor state) before the screen runs. Also patches the map page sizes and flags for the
 * current game mode.
 */
VOID initStatusScreen(VOID)
{
    register STATUS* pSt;
    register ULONG i;               // slot / draw mode countdown

    MAP_DATA* pMapData;             // map page layout table
    ITEM_WORK* pItem;               // Item_work

    i = 10;
    pSt = &St;
    pItem = G.SaveData.Item_work;

    if (SysFlag(SYS_EX_BATTLE))
    {
        switch (G.SaveData.Player_life)
        {
        case EX_PL_LEON:
        case EX_PL_ADA:
            Cd_read(ST0_TIM, ST_IMG_BUF, CD_READ_VSYNC, D_80011B14);
            break;
        case EX_PL_CLAIRE:
            Cd_read(ST1_TIM, ST_IMG_BUF, CD_READ_VSYNC, D_80011B18);
            break;
        case EX_PL_CHRIS:
            Cd_read(ST1__TIM, ST_IMG_BUF, CD_READ_VSYNC, D_80011B18);
            break;
        }
    }
    else
    {
        Cd_read(ST1_TIM, ST_IMG_BUF, CD_READ_VSYNC, D_80011B18);
    }

    SetTexturePage(26, 4);
    Mapping_tim(ST_IMG_BUF);
    SetTexturePage(27, 10);
    Mapping_tim(ST_TIM_BUF2);
    Cd_read(ITEMALL_PIX, ST_IMG_BUF, CD_READ_VSYNC, D_80011B1C);

    do
    {
        i--;
        if (pItem[i].Size == 0x02)
        {
            Pix_trans((i >> 1) + i, ST_IMG_BUF + (pItem[i].Id + 0x56) * 300);
        }
        else
        {
            Pix_trans((i >> 1) + i, ST_IMG_BUF + pItem[i].Id * 300);
        }
    } while (i != 0);

    // St.Dmode slots 0..7 (both buffers), tpage 0x9B
    i = 8;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i][0], 0, 0, 0x9B, NULL);
        SetDrawMode(&St.Dmode[i][1], 0, 0, 0x9B, NULL);
    } while (i != 0);

    // St.Dmode slots 8..13, tpage 0x1B
    i = 6;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0x8][0], 0, 0, 0x1B, NULL);
        SetDrawMode(&St.Dmode[i + 0x8][1], 0, 0, 0x1B, NULL);
    } while (i != 0);

    // St.Dmode slots 14..17, tpage 0x9A; then 18 (0x97) and 21..23 (0xB7, 0x17, 0x1B); 19 and 20 stay unset
    i = 4;
    do
    {
        i--;
        SetDrawMode(&St.Dmode[i + 0xE][0], 0, 0, 0x9A, NULL);
        SetDrawMode(&St.Dmode[i + 0xE][1], 0, 0, 0x9A, NULL);
    } while (i != 0);

    SetDrawMode((DR_MODE*)&St.Dmode[0x12][0], 0, 0, 0x97, NULL);
    SetDrawMode((DR_MODE*)&St.Dmode[0x12][1], 0, 0, 0x97, NULL);
    SetDrawMode(&St.Dmode[0x15][0], 0, 0, 0xB7, NULL);
    SetDrawMode(&St.Dmode[0x15][1], 0, 0, 0xB7, NULL);
    SetDrawMode(&St.Dmode[0x16][0], 0, 0, 0x17, NULL);
    SetDrawMode(&St.Dmode[0x16][1], 0, 0, 0x17, NULL);
    SetDrawMode(&St.Dmode[0x17][0], 0, 0, 0x1B, NULL);
    SetDrawMode(&St.Dmode[0x17][1], 0, 0, 0x1B, NULL);

    pSt->St_type = ST_TYPE_MAIN;
    pSt->Machinegun_trg = 0;
    pSt->Pl_chenge_flg  = 0;
    pSt->dm00 = 0;
    pSt->Equip_pending_flg = 0;
    pSt->Main_rtn = ST_PHASE_INIT;
    pSt->Sub_rtn0 = ST_FADE_SET;
    pSt->Sub_rtn1 = ST_STATE_CLEAR;
    pSt->Sub_rtn2 = ST_STATE_CLEAR;
    pSt->Sub_rtn3 = ST_STATE_CLEAR;
    pSt->Sub_rtn4 = ST_STATE_CLEAR;
    pSt->Sub_rtn5 = ST_STATE_CLEAR;
    pSt->Sub_rtn6 = ST_STATE_CLEAR;

    if (Inventory(pSt->Equip_item_no).Num != 0)
    {
        G.Player.Status_flg |= STATUS_FLG_TAMA_CK;
    }
    if (G.SaveData.Key_idx != KEY_TYPE_C)
    {
        Flg_on(&G.SaveData.Weapon_mugen, MUGEN_MANUAL_AIM_NO);
    }
    if (StatFlag(STAT_SCENARIO_B))
    {
        Map(0x11).pMap_data[4].W = 44;
    }
    else
    {
        Map(0x11).pMap_data[4].W = 95;
    }

    if (SysFlag(SYS_EX_BATTLE) || StatFlag(STAT_4TH_SURVIVOR | STAT_SCENARIO_B))
    {
        pMapData = Map(6).pMap_data;
        pMapData[8].U = 48;
        pMapData[8].V = 72;
        pMapData[8].W = 40;
        pMapData[8].H = 33;
        pMapData[8].C_pos_x = 103;
        pMapData[8].C_pos_y = 103;
        if (!SysFlag(SYS_ENDING))
        {
            Flg_on(&G.SaveData.Map_c_flg, MAP_C_FLG_30B);
        }
        pMapData[0].Pl1_flg = 0;
        pMapData[1].Pl1_flg = 0;
        pMapData[2].Pl1_flg = 0;
        pMapData[9].Pl1_flg = 0;
        pMapData = Map(5).pMap_data;
        pMapData[1].Pl1_flg  = 0;
        pMapData[9].Pl1_flg  = 0;
        pMapData[10].Pl1_flg = 0;
    }
    else
    {
        MAP_DATA* pMapData;    // shadows the outer pMapData
        pMapData = Map(6).pMap_data;
        pMapData[8].U = 40;
        pMapData[8].V = 120;
        pMapData[8].W = 20;
        pMapData[8].H = 18;
        pMapData[8].C_pos_x = 123;
        pMapData[8].C_pos_y = 102;
        pMapData[0].Pl1_flg = 0x01;
        pMapData[1].Pl1_flg = 0x01;
        pMapData[2].Pl1_flg = 0x01;
        pMapData[9].Pl1_flg = 0x01;
        pMapData = Map(5).pMap_data;
        pMapData[1].Pl1_flg  = 0x01;
        pMapData[9].Pl1_flg  = 0x01;
        pMapData[10].Pl1_flg = 0x01;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        if (!SysFlag(SYS_ENDING))
        {
            Flg_on(&G.SaveData.Map_c_flg, MAP_C_FLG_10A);
        }
    }
}
