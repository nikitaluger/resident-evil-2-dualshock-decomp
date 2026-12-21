/* identical to func_80072C6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct { UCHAR pad[0x14]; } SPRT;
typedef struct { ULONG tag; UCHAR pad[8]; } DR_MODE;
typedef struct { UCHAR Id; UCHAR Num; UCHAR Size; UCHAR dummy; } ITEM_WORK;
typedef struct { UCHAR Item_max; UCHAR Item_attribute; UCHAR Item_num_col; UCHAR Item_mix_num; void* Item_mix_data; } ITEM_DATA;

typedef struct
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR pad0[8-3];
    UCHAR Equip_item_no;
    UCHAR pad1[0x10-9];
    UCHAR St_type;
    UCHAR pad2[0x24-0x11];
    UCHAR Ibox_sel;
    SCHAR Ibox_moxe;
    UCHAR pad3[0x34-0x26];
    SHORT Itemlist_pos_x;
    SHORT Itemlist_pos_y;
    UCHAR pad4[0xE08-0x38];
    DR_MODE Dmode[24][2];
} STATUS_S;

typedef struct
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8-0x40];
    UCHAR Cbuf_id;
    UCHAR pad1[0x8400-0x23F9];
    struct
    {
        UCHAR pad0[0xC4];
        UCHAR Max_item_num;
        UCHAR pad1[0x454-0xC5];
        ITEM_WORK Item_work[11];
        ITEM_WORK Item_boxwork[64];
    } SaveData;
} GLOBAL_S;

extern GLOBAL_S gGpuWork;
#define G gGpuWork
extern STATUS_S g_statusScreenWork;
#define St g_statusScreenWork
extern ITEM_DATA D_800A9DD8[101];
#define Item_data_tbl D_800A9DD8
extern SHORT D_800AADB4[18][2];
#define N_pos D_800AADB4
#define ST_NUM_SPRT ((SPRT*)0x80199600)
#define OT_NUM 3
#define ST_TYPE_MAIN 0
#define ST_TYPE_ITEM_BOX 1
#define BOX_STEP_SCROLL_UP 2
#define BOX_STEP_SCROLL_DOWN 3
#define Inventory(i) (G.SaveData.Item_work[(i)])
#define Storage(i) (G.SaveData.Item_boxwork[(i)])

ULONG drawNumberSprites(SPRT* sp, ULONG in, ULONG pos, ULONG mode);
void addPrimitive();

/**
 * Draws quantity numbers for inventory and item-box slots on the status screen, including the equipped
 * item and the visible scrolling box rows, then queues the number draw-mode primitive.
 */
VOID drawStatusItemQuantities(VOID)
{
    register SPRT* sp;
    register STATUS_S* status;
    register ITEM_WORK* itemWork;
    register ITEM_DATA* itemData;
    register ULONG i;
    register ULONG equipOffset;
    register ULONG colorFlag;
    register LONG scrollOffset;

    sp = ST_NUM_SPRT;
    status = &St;
    itemData = Item_data_tbl;
    i = 13;
    equipOffset = 0;

    if (G.Cbuf_id != 0)
    {
        sp = ST_NUM_SPRT + 1;
    }
    do
    {
        i--;
        itemWork = &Inventory(i);
        colorFlag = (itemData[itemWork->Id].Item_num_col & 0x80) ? 10 : 0;
        if (itemWork->Size == 2 || i >= G.SaveData.Max_item_num)
        {
            sp += 8;
        }
        else
        {
            sp = (SPRT*)drawNumberSprites(sp, itemWork->Num, ((N_pos[i][0] + status->Itemlist_pos_x) << 16) + N_pos[i][1] + status->Itemlist_pos_y, itemData[itemWork->Id].Item_num_col | (colorFlag << 16));
        }
    } while (i != 0);

    itemWork = &Inventory(status->Equip_item_no);
    if (status->Equip_item_no != 0x80)
    {
        colorFlag = (itemData[itemWork->Id].Item_num_col & 0x80) ? 10 : 0;
        if (itemWork->Size == 0)
        {
            equipOffset = 20;
        }
        if (status->St_type == ST_TYPE_ITEM_BOX)
        {
            equipOffset += 54;
        }
        sp = (SPRT*)drawNumberSprites(sp, itemWork->Num, ((N_pos[11][0] + status->Itemlist_pos_x + equipOffset) << 16) + (N_pos[11][1] + status->Itemlist_pos_y), itemData[itemWork->Id].Item_num_col | (colorFlag << 16));
    }
    else
    {
        sp += 8;
    }

    if (status->St_type == ST_TYPE_ITEM_BOX)
    {
        if (status->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            itemWork = &Storage((status->Ibox_sel + 5) & 0x3F);
            scrollOffset = 82;
        }
        if (status->Sub_rtn1 == BOX_STEP_SCROLL_UP)
        {
            itemWork = &Storage((status->Ibox_sel - 1) & 0x3F);
            scrollOffset = -38;
        }
        colorFlag = (itemData[itemWork->Id].Item_num_col & 0x80) ? 10 : 0;
        if (status->Sub_rtn1 == BOX_STEP_SCROLL_UP || status->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            sp = (SPRT*)drawNumberSprites(sp, itemWork->Num, ((N_pos[i + 12][0] + status->Itemlist_pos_x) << 16) + (status->Itemlist_pos_y + status->Ibox_moxe + scrollOffset), itemData[itemWork->Id].Item_num_col | (colorFlag << 16));
        }

        i = 5;
        do
        {
            i--;
            itemWork = &Storage((status->Ibox_sel + i) & 0x3F);
            colorFlag = (itemData[itemWork->Id].Item_num_col & 0x80) ? 10 : 0;
            sp = (SPRT*)drawNumberSprites(sp, itemWork->Num, ((N_pos[i + 13][0] + status->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + status->Itemlist_pos_y + status->Ibox_moxe, itemData[itemWork->Id].Item_num_col | (colorFlag << 16));
        } while (i != 0);
    }
    addPrimitive(&G.Ot0[G.Cbuf_id][OT_NUM], &St.Dmode[13][G.Cbuf_id]);
}
