/* identical to func_80074BB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct DR_MODE { ULONG tag; ULONG pad[2]; } DR_MODE;
typedef struct SPRT
{
    UCHAR tag[4];
    UCHAR r0;
    UCHAR g0;
    UCHAR b0;
    UCHAR code;
    SHORT x0;
    SHORT y0;
    UCHAR u0;
    UCHAR v0;
    USHORT clut;
    SHORT w;
    SHORT h;
} SPRT;
typedef struct STATUS
{
    UCHAR pad0[0x10];
    UCHAR St_type;
    UCHAR pad1[0x34 - 0x11];
    SHORT Itemlist_pos_x;
    SHORT Itemlist_pos_y;
    UCHAR pad2[0xE08 - 0x38];
    DR_MODE Dmode[24][2];
} STATUS;
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
typedef struct ITEM_WORK
{
    UCHAR Id;
    UCHAR Num;
    UCHAR Size;
    UCHAR dummy;
} ITEM_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0xC4];
    UCHAR Max_item_num;
    UCHAR pad1[0x454 - 0xC5];
    ITEM_WORK Item_work[11];
} SAVE_DATA;
typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
    UCHAR pad1[0x8400 - 0x23F9];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern SHORT itemListPanelPosTbl[7][2];
#define Itemlist_pos_tbl itemListPanelPosTbl
#define ST_ITEMLIST_SPRT ((SPRT*)0x8019AC00)
#define OT_LIST 5
#define ST_TYPE_ITEM_BOX 1
#define ITEM_78 78
#define ITEM_82 82
#define Inventory(i) (G.SaveData.Item_work[(i)])
#define setWH(p, _a, _b) { (p)->w = (_a); (p)->h = (_b); }
#define setUV0(p, _a, _b) { (p)->u0 = (_a); (p)->v0 = (_b); }
USHORT computeClut(INT, INT);
VOID addPrimitive(VOID*, VOID*);
/**
 * Draws the item list window into the current ordering table: the row panels sized from the saved max
 * item count, the selected item-box panel, and the icon/clut for the inventory slot. The 7-entry panel
 * offset table supplies each panel's X/Y position.
 */
VOID drawItemList(VOID)
{
    register SPRT* sprt;
    register ULONG* ot;
    register ULONG panel;
    register LONG posX;
    register LONG posY;
    register ULONG maxItemNum;  // Max_item_num, sets the panel height

    sprt = ST_ITEMLIST_SPRT;
    ot = &G.Ot0[G.Cbuf_id][OT_LIST];
    posX = St.Itemlist_pos_x;
    posY = St.Itemlist_pos_y;
    maxItemNum = G.SaveData.Max_item_num;
    panel = 7;

    Itemlist_pos_tbl[4][1] = (maxItemNum - 6) * 15 + 93;

    if (G.Cbuf_id)
    {
        sprt++;
    }
    do
    {
        panel--;
        setWH(sprt, 5, (maxItemNum >> 1) * 30);
        sprt->x0 = Itemlist_pos_tbl[panel][0] + posX;
        sprt->y0 = Itemlist_pos_tbl[panel][1] + posY;
        addPrimitive(ot, sprt);
        sprt += 2;
    } while (panel > 5);

    do
    {
        panel--;
        sprt->x0 = Itemlist_pos_tbl[panel][0] + posX;
        sprt->y0 = Itemlist_pos_tbl[panel][1] + posY;
        if (St.St_type != ST_TYPE_ITEM_BOX || panel != 2)
        {
            addPrimitive(ot, sprt);
        }
        sprt += 2;
    } while (panel > 2);
    addPrimitive(ot, &St.Dmode[2][G.Cbuf_id]);

    do
    {
        panel--;
        sprt->x0 = Itemlist_pos_tbl[panel][0] + posX;
        sprt->y0 = Itemlist_pos_tbl[panel][1] + posY;
        if (panel)
        {
            setWH(sprt, 80, (maxItemNum >> 1) * 30);
        }
        else
        {
            if (Inventory(10).Id == ITEM_78)
            {
                setUV0(sprt, 0x50, 0x5A);
            }
            if (Inventory(10).Id == ITEM_82)
            {
                setUV0(sprt, 0x50, 0x78);
            }
        }
        sprt->clut = computeClut(0, 485);
        addPrimitive(ot, sprt);
        sprt += 2;
    } while (panel);
    addPrimitive(ot, &St.Dmode[14][G.Cbuf_id]);
}
