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
typedef struct { ULONG tag; UCHAR pad[8]; } DR_MODE;
typedef struct { ULONG tag; UCHAR r0,g0,b0,code; USHORT x0,y0; UCHAR u0,v0; USHORT clut; USHORT w,h; } SPRT;
typedef struct
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR pad0[0xC - 3];
    UCHAR Icursol_main;
    UCHAR pad1[0x1E - 0xD];
    SCHAR X0;
    SCHAR Y0;
    UCHAR pad2[0x28 - 0x20];
    UCHAR blink_timer0;
    UCHAR blink_sw0;
    UCHAR pad3[0x34 - 0x2A];
    SHORT Itemlist_pos_x;
    SHORT Itemlist_pos_y;
    UCHAR pad4[0xE08 - 0x38];
    DR_MODE Dmode[24][2];
} STATUS_S;
typedef struct
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
} GLOBAL_S;
extern STATUS_S gStatus;
#define St gStatus
extern GLOBAL_S gGame;
#define G gGame
extern SHORT gItemCursorPosTbl[9][2];
#define Cursol0_pos_tbl gItemCursorPosTbl
#define ST_CURSOL0_SPRT ((SPRT*)0x8019BC00)
#define OT_CURSOR 2
#define ITEM_STEP_LIST 0
void addPrimToList();
/**
 * Positions and queues the item-list cursor: three SPRT cells plus a DR_MODE on the cursor OT entry.
 * It advances the blink timer (toggling direction at its limits), offsets the cursor origin by the
 * selected slot in the item grid, and fills each sprite's position from the cursor position table and
 * its RGB from the blink level.
 */
VOID drawItemListCursor(register ULONG type)
{
    register SPRT* sp;
    register ULONG* ot;
    register STATUS_S* pSt;
    register LONG x;       // item list origin + X0 + slot offset
    register LONG y;       // item list origin + Y0 + slot offset
    register ULONG i;
    register ULONG blink;  // new blink brightness
    register ULONG im;     // Icursol_main, kept zero-extended in one register for the compare, mask and shift

    sp = ST_CURSOL0_SPRT;
    i = 3;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    pSt = &St;
    x = St.Itemlist_pos_x + St.X0;
    y = St.Itemlist_pos_y + St.Y0;
    type *= 3;
    if (St.Sub_rtn1 != ITEM_STEP_LIST)
    {
        blink = 0x3C;
    }
    else if (St.blink_sw0 != 0)
    {
        if (St.blink_timer0 < 0x32)
        {
            St.blink_sw0 = 0;
        }
        blink = St.blink_timer0 - 3;
    }
    else
    {
        if (St.blink_timer0 > 0x78)
        {
            St.blink_sw0 = 1;
        }
        blink = St.blink_timer0 + 3;
    }
    St.blink_timer0 = blink;
    im = pSt->Icursol_main;
    if (im == 10)
    {
        x += 40;
        y -= 38;
    }
    else
    {
        x += (im & 1) * 40;
        y += (im >> 1) * 30;
    }
    if (G.Cbuf_id != 0)
    {
        sp++;
    }
    do
    {
        i--;
        sp->x0 = Cursol0_pos_tbl[i + type][0] + x;
        sp->y0 = Cursol0_pos_tbl[i + type][1] + y;
        sp->r0 = pSt->blink_timer0;
        sp->g0 = pSt->blink_timer0;
        sp->b0 = pSt->blink_timer0;
        addPrimToList(ot, sp);
        sp += 2;
    } while (i != 0);
    addPrimToList(ot, &St.Dmode[0x8][G.Cbuf_id]);
}
