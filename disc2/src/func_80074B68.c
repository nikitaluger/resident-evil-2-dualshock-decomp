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
extern STATUS D_800D5BA8;
#define St D_800D5BA8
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
extern GLOBAL D_800CC1A0;
#define G D_800CC1A0
extern SHORT D_800AB0C8[7][2];
#define Itemlist_pos_tbl D_800AB0C8
#define ST_ITEMLIST_SPRT ((SPRT*)0x8019AC00)
#define OT_LIST 5
#define ST_TYPE_ITEM_BOX 1
#define ITEM_78 78
#define ITEM_82 82
#define Inventory(i) (G.SaveData.Item_work[(i)])
#define setWH(p, _a, _b) { (p)->w = (_a); (p)->h = (_b); }
#define setUV0(p, _a, _b) { (p)->u0 = (_a); (p)->v0 = (_b); }
USHORT func_8008F7E0(INT, INT);
VOID func_8008F8D0(VOID*, VOID*);
VOID func_80074B68(VOID)
{
    register SPRT* sp;
    register ULONG* ot;
    register ULONG j;
    register LONG x;
    register LONG y;
    register ULONG max_num;  // Max_item_num, sets the panel height

    sp = ST_ITEMLIST_SPRT;
    ot = &G.Ot0[G.Cbuf_id][OT_LIST];
    x = St.Itemlist_pos_x;
    y = St.Itemlist_pos_y;
    max_num = G.SaveData.Max_item_num;
    j = 7;

    Itemlist_pos_tbl[4][1] = (max_num - 6) * 15 + 93;

    if (G.Cbuf_id)
    {
        sp++;
    }
    do
    {
        j--;
        setWH(sp, 5, (max_num >> 1) * 30);
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        func_8008F8D0(ot, sp);
        sp += 2;
    } while (j > 5);

    do
    {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (St.St_type != ST_TYPE_ITEM_BOX || j != 2)
        {
            func_8008F8D0(ot, sp);
        }
        sp += 2;
    } while (j > 2);
    func_8008F8D0(ot, &St.Dmode[2][G.Cbuf_id]);

    do
    {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (j)
        {
            setWH(sp, 80, (max_num >> 1) * 30);
        }
        else
        {
            if (Inventory(10).Id == ITEM_78)
            {
                setUV0(sp, 0x50, 0x5A);
            }
            if (Inventory(10).Id == ITEM_82)
            {
                setUV0(sp, 0x50, 0x78);
            }
        }
        sp->clut = func_8008F7E0(0, 485);
        func_8008F8D0(ot, sp);
        sp += 2;
    } while (j);
    func_8008F8D0(ot, &St.Dmode[14][G.Cbuf_id]);
}
