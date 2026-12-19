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

extern GLOBAL_S D_800CC1A0;
#define G D_800CC1A0
extern STATUS_S D_800D5BA8;
#define St D_800D5BA8
extern LIGHT_CUT_DATA* D_800DCB84;
extern UCHAR D_800D4DB8;
extern UCHAR D_800DFBD2;
extern CODE_PTR D_800A9328[5][3];
extern LIGHT_CUT_DATA D_800A9364;
extern UCHAR D_800A9DE2;

void func_800320FC();
void func_8002BDA8();
void func_80039480();
void func_8008DDDC();
s32 func_80012FB8();
void func_80069BB4();
s32 func_80077318();
void func_80074A4C();
void func_80072BD4();
void func_80074E38();
void func_80075318();
void func_80073838();
void func_80073208();
void func_80073530();
void func_800742B8();
void func_800751A4();
void func_80073D58();
void func_80069EEC();
void func_80069714();
void func_80031FB0();

VOID func_800689D8(VOID)
{
    register STATUS_S* pSt;
    register ULONG i;
    register GLOBAL_S* pG;
    UCHAR* pNumCol;

    pSt = &St;
    pG = &G;

    func_800320FC(0);
    func_8002BDA8(2, 0x200808);
    func_80039480(0xF01C, 0x60A);
    func_8008DDDC(0xD0);
    D_800DFBD2 = 0;

    if (St.Pl_chenge_flg != 0)
    {
        func_80012FB8(0xA9, 0x80198000, 0, "ITEM ALL");
        i = 10;
        do
        {
            i--;
            if (pG->SaveData.Item_work[i].Size == 0x02)
            {
                func_80069BB4((i >> 1) + i, (ULONG*)0x80198000 + (pG->SaveData.Item_work[i].Id + 0x56) * 300);
            }
            else
            {
                func_80069BB4((i >> 1) + i, (ULONG*)0x80198000 + pG->SaveData.Item_work[i].Id * 300);
            }
        } while (i != 0);
        pSt->Pl_chenge_flg = 0;
    }

    if (func_80077318(G.SaveData.Item_flg, 0x3F) != 0)
    {
        G.SaveData.Max_item_num = 10;
    }

    if (func_80077318(G.SaveData.Scenario_flg, 0xA2) != 0)
    {
        G.SaveData.Item_work[10].Id = 47;
    }

    i = 1;
    pNumCol = &D_800A9DE2;
    do
    {
        if (func_80077318(&G.SaveData.Weapon_mugen, i) != 0)
        {
            *pNumCol |= 0x10;
        }
        else
        {
            *pNumCol &= ~0x10;
        }
        i++;
        pNumCol += 8;
    } while (i < 0x14);

    D_800DCB84 = (G.pRoom)->pLight;
    D_800D4DB8 = (UCHAR)G.SaveData.Cut_no;
    G.SaveData.Cut_no = 0;
    G.Next_cut_no = 0;
    (G.pRoom)->pLight = &D_800A9364;

    func_80074A4C();
    func_80072BD4();
    func_80074E38();
    func_80075318();
    func_80073838();
    func_80073208();
    func_80073530();
    func_800742B8();
    func_800751A4();
    func_80073D58();

    pSt->Main_rtn = 0;
    pSt->Sub_rtn0 = 0;
    pSt->Sub_rtn1 = 0;
    pSt->Sub_rtn2 = 0;
    pSt->Sub_rtn3 = 0;
    pSt->Sub_rtn4 = 0;
    pSt->Sub_rtn5 = 0;
    pSt->Sub_rtn6 = 0;
    pSt->Icursol_main = 0;
    pSt->Icursol_sub = 0;

    if (pSt->Equip_pending_flg != 0)
    {
        pSt->Equip_item_no_old = 0x80;
        pSt->Equip_item_id_old = 0;
        pSt->Equip_pending_flg = 0;
        pSt->Equip_item_no = pSt->Equip_pending_no;
        pSt->Equip_item_id = pSt->Equip_pending_id;
    }
    else
    {
        pSt->Equip_item_no_old = pSt->Equip_item_no;
        pSt->Equip_item_id_old = pSt->Equip_item_id;
    }

    pSt->Exit_flg = 1;
    pSt->Sub_pos_x = 0;
    pSt->Sub_pos_y = 0;
    func_80069EEC(0);
    func_80069714();

    do
    {
        (D_800A9328[pSt->St_type][pSt->Main_rtn])();
        func_80031FB0(1);
    } while (1);
}
