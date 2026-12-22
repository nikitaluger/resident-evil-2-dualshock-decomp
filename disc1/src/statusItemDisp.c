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

extern GLOBAL_S gGame;
#define G gGame
extern STATUS_S gStatus;
#define St gStatus
extern ITEM_DATA Item_info[101];
#define Item_data_tbl Item_info
extern SHORT gItemIconPosTbl[18][2];
#define N_pos gItemIconPosTbl
#define ST_NUM_SPRT ((SPRT*)0x80199600)
#define OT_NUM 3
#define ST_TYPE_MAIN 0
#define ST_TYPE_ITEM_BOX 1
#define BOX_STEP_SCROLL_UP 2
#define BOX_STEP_SCROLL_DOWN 3
#define Inventory(i) (G.SaveData.Item_work[(i)])
#define Storage(i) (G.SaveData.Item_boxwork[(i)])

ULONG itemIconDisp(SPRT* sp, ULONG in, ULONG pos, ULONG mode);
void addPrimToList();

/**
 * Builds the status screen's item sprites: walks the player's inventory slots (skipping
 * empty/oversized ones), draws each item icon and count with itemIconDisp, draws the equipped item
 * highlight, and when the item box is open also draws the scroll preview and the five visible box
 * slots. Finally queues the sprite list on the current OT buffer.
 */
VOID statusItemDisp(VOID)
{
    register SPRT* sp;
    register STATUS_S* pSt;
    register ITEM_WORK* i_work;
    register ITEM_DATA* i_data;
    register ULONG i;
    register ULONG pps;
    register ULONG per;
    register LONG add;

    sp = ST_NUM_SPRT;
    pSt = &St;
    i_data = Item_data_tbl;
    i = 13;
    pps = 0;

    if (G.Cbuf_id != 0)
    {
        sp = ST_NUM_SPRT + 1;
    }
    do
    {
        i--;
        i_work = &Inventory(i);
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (i_work->Size == 2 || i >= G.SaveData.Max_item_num)
        {
            sp += 8;
        }
        else
        {
            sp = (SPRT*)itemIconDisp(sp, i_work->Num, ((N_pos[i][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i][1] + pSt->Itemlist_pos_y, i_data[i_work->Id].Item_num_col | (per << 16));
        }
    } while (i != 0);

    i_work = &Inventory(pSt->Equip_item_no);
    if (pSt->Equip_item_no != 0x80)
    {
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (i_work->Size == 0)
        {
            pps = 20;
        }
        if (pSt->St_type == ST_TYPE_ITEM_BOX)
        {
            pps += 54;
        }
        sp = (SPRT*)itemIconDisp(sp, i_work->Num, ((N_pos[11][0] + pSt->Itemlist_pos_x + pps) << 16) + (N_pos[11][1] + pSt->Itemlist_pos_y), i_data[i_work->Id].Item_num_col | (per << 16));
    }
    else
    {
        sp += 8;
    }

    if (pSt->St_type == ST_TYPE_ITEM_BOX)
    {
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            i_work = &Storage((pSt->Ibox_sel + 5) & 0x3F);
            add = 82;
        }
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP)
        {
            i_work = &Storage((pSt->Ibox_sel - 1) & 0x3F);
            add = -38;
        }
        per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP || pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            sp = (SPRT*)itemIconDisp(sp, i_work->Num, ((N_pos[i + 12][0] + pSt->Itemlist_pos_x) << 16) + (pSt->Itemlist_pos_y + pSt->Ibox_moxe + add), i_data[i_work->Id].Item_num_col | (per << 16));
        }

        i = 5;
        do
        {
            i--;
            i_work = &Storage((pSt->Ibox_sel + i) & 0x3F);
            per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
            sp = (SPRT*)itemIconDisp(sp, i_work->Num, ((N_pos[i + 13][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + pSt->Itemlist_pos_y + pSt->Ibox_moxe, i_data[i_work->Id].Item_num_col | (per << 16));
        } while (i != 0);
    }
    addPrimToList(&G.Ot0[G.Cbuf_id][OT_NUM], &St.Dmode[13][G.Cbuf_id]);
}
