/* identical to func_800710DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct ITEM_WORK { UCHAR Id, Num, Size, dummy; } ITEM_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0x5C4];
    ITEM_WORK Item_boxwork[64];
} SAVE_DATA;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x211C - 0x40];
    USHORT Padd1;
    UCHAR pad1[0x23F8 - 0x211E];
    UCHAR Cbuf_id;
    UCHAR pad2[0x82BC - 0x23F9];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct DR_MODE { ULONG tag; ULONG code[2]; } DR_MODE;

typedef struct STATUS
{
    UCHAR Main_rtn, Sub_rtn0, Sub_rtn1;
    UCHAR pad0[0x24 - 3];
    UCHAR Ibox_sel;
    SCHAR Ibox_moxe;
    UCHAR pad1[0x50 - 0x26];
    SHORT Ibox_pos_x, Ibox_pos_y;
    UCHAR pad2[0xE08 - 0x54];
    DR_MODE Dmode[24][2];
} STATUS;

typedef struct { ULONG addr:24; ULONG len:8; } P_TAG;
typedef struct { UCHAR tag[4]; UCHAR r0, g0, b0, code; SHORT x0, y0; UCHAR u0, v0; USHORT clut; USHORT w, h; } SPRT;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    SHORT x1, y1;
    UCHAR u1, v1;
    USHORT tpage;
    SHORT x2, y2;
    UCHAR u2, v2;
    USHORT pad2;
    SHORT x3, y3;
    UCHAR u3, v3;
    USHORT pad3;
} POLY_FT4;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    SHORT x1, y1;
    SHORT x2, y2;
    SHORT x3, y3;
} POLY_F4;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    SHORT x1, y1;
} LINE_F2;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS gStatusWork;
#define St gStatusWork
extern SHORT g_itemBoxHighlightPulse;
#define Move_x g_itemBoxHighlightPulse
extern USHORT g_itemBoxHighlightDir;
#define sw g_itemBoxHighlightDir
extern UCHAR g_itemBoxSlotRowTable[4][4];
#define f4_tbl g_itemBoxSlotRowTable
extern USHORT g_itemBoxSpritePosTable[25][2];
#define Ibox_pos_tbl g_itemBoxSpritePosTable

#define pStorage(i) (pG->SaveData.Item_boxwork[(i)])

#define ST_PRIM_A ((POLY_FT4*)0x80198000)
#define ST_PRIM_B ((POLY_F4*)0x80198800)
#define ST_PRIM_C ((LINE_F2*)0x80199000)
#define ST_PRIM_D ((SPRT*)0x80199200)

#define setXY0(p, px, py) (((p)->x0 = (px)), ((p)->y0 = (py)))
#define setXY2(p, px0, py0, px1, py1) (((p)->x0 = (px0)), ((p)->y0 = (py0)), ((p)->x1 = (px1)), ((p)->y1 = (py1)))
#define setXY4(p, px0, py0, px1, py1, px2, py2, px3, py3) (((p)->x0 = (px0)), ((p)->y0 = (py0)), ((p)->x1 = (px1)), ((p)->y1 = (py1)), ((p)->x2 = (px2)), ((p)->y2 = (py2)), ((p)->x3 = (px3)), ((p)->y3 = (py3)))
#define setUV0(p, pu, pv) (((p)->u0 = (pu)), ((p)->v0 = (pv)))
#define setUV4(p, pu0, pv0, pu1, pv1, pu2, pv2, pu3, pv3) (((p)->u0 = (pu0)), ((p)->v0 = (pv0)), ((p)->u1 = (pu1)), ((p)->v1 = (pv1)), ((p)->u2 = (pu2)), ((p)->v2 = (pv2)), ((p)->u3 = (pu3)), ((p)->v3 = (pv3)))
#define setRGB0(p, pr, pg, pb) (((p)->r0 = (pr)), ((p)->g0 = (pg)), ((p)->b0 = (pb)))
#define getaddr(p) (((P_TAG*)(p))->addr)
#define setaddr(p, a) (((P_TAG*)(p))->addr = (a))
#define addPrim(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (ULONG)(p)); }

#define ITEM_NO_ITEM 100
#define BOX_STEP_LIST 0
#define BOX_STEP_SCROLL_UP 2
#define BOX_STEP_SCROLL_DOWN 3
#define ST_BOX_MENU 2
#define OT_CURSOR 2
#define OT_PANEL 6
#define MOJI_PRI_BACK 6
#define PAD_L1 0x0004
#define PAD_R1 0x0008
#define PAD_UP 0x1000
#define PAD_DOWN 0x4000
#define KeyPressPad1(mask) (G.Padd1 & (mask))

extern VOID addPrimitive(ULONG* ot, VOID* prim);
#define AddPrim addPrimitive
extern ULONG computeClut(ULONG x, ULONG y);
#define GetClut computeClut
extern VOID drawItemName(LONG x, LONG y, ULONG at, ULONG id);
#define St_disp_name drawItemName

/**
 * Draws the item box storage screen: renders slot backgrounds, frame and scroll-arrow sprites, visible
 * item icons and names, and the pulsing selection cursor lines.
 */
VOID drawItemBoxScreen(VOID)
{
    register POLY_FT4* pft4;
    register POLY_F4* pf4;
    register LINE_F2* lf2;
    register SPRT* sp;
    register ULONG* pOt;
    register ULONG* pOt2;
    register ULONG x;
    register ULONG y;
    register ULONG i;
    register LONG add_x;
    register LONG add_y;
    register LONG sel;
    register GLOBAL* pG;
    register STATUS* pSt;

    pG = &G;
    pSt = &St;
    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;

    pOt = &G.Ot0[pG->Cbuf_id][OT_CURSOR];
    pOt2 = &G.Ot0[pG->Cbuf_id][OT_PANEL];
    x = pSt->Ibox_pos_x;
    y = pSt->Ibox_pos_y;

    if (pG->Cbuf_id)
    {
        sp++;
        pft4++;
        lf2++;
        pf4++;
    }

    if (sw)
    {
        Move_x -= 2;
    }
    else
    {
        Move_x += 2;
    }
    if (Move_x >= 0x3F)
    {
        Move_x = 63;
        sw = 1;
    }
    if (Move_x <= 0)
    {
        Move_x = 0;
        sw = 0;
    }

    i = 4;
    do
    {
        i--;
        setXY4(pf4, x + 6, f4_tbl[i][0] + y, x + 197, f4_tbl[i][0] + y, x + 6, f4_tbl[i][0] + y + 20, x + 197, f4_tbl[i][0] + y + 20);
        setRGB0(pf4, f4_tbl[i][1], f4_tbl[i][2], f4_tbl[i][3]);
        AddPrim(pOt, pf4);
        pf4 += 2;
    } while (i);

    setXY0(sp, Ibox_pos_tbl[24][0] + x, Ibox_pos_tbl[24][1] + y);
    sp->clut = GetClut(256, 496);
    if (pSt->Sub_rtn0 == ST_BOX_MENU)
    {
        setRGB0(sp, 0x80, 0x80, 0x80);
    }
    else
    {
        setRGB0(sp, 0x40, 0x40, 0x40);
    }
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[11][pG->Cbuf_id]);

    setXY0(sp, Ibox_pos_tbl[23][0] + x, Ibox_pos_tbl[23][1] + y);
    sp->clut = GetClut(0, 484);
    AddPrim(pOt, sp);
    sp += 2;
    AddPrim(pOt, &St.Dmode[1][pG->Cbuf_id]);

    setXY0(sp, Ibox_pos_tbl[22][0] + x, Ibox_pos_tbl[22][1] + y);
    if (KeyPressPad1(PAD_R1 | PAD_DOWN) && pSt->Sub_rtn1 != BOX_STEP_LIST)
    {
        setUV0(sp, 0x12, 0x64);
    }
    else
    {
        setUV0(sp, 0x12, 0x78);
    }
    AddPrim(pOt, sp);
    sp += 2;

    setXY0(sp, Ibox_pos_tbl[21][0] + x, Ibox_pos_tbl[21][1] + y);
    if (KeyPressPad1(PAD_L1 | PAD_UP) && pSt->Sub_rtn1 != BOX_STEP_LIST)
    {
        setUV0(sp, 0x12, 0x3C);
    }
    else
    {
        setUV0(sp, 0x12, 0x50);
    }
    AddPrim(pOt, sp);
    sp += 2;

    i = 5;
    do
    {
        i--;
        setXY0(sp, Ibox_pos_tbl[20 - i][0] + x, Ibox_pos_tbl[20 - i][1] + y + ((pSt->Ibox_sel + i) & 0x3F) * 2);
        AddPrim(pOt, sp);
        sp += 2;
    } while (i);

    i = 16;
    do
    {
        i--;
        setXY0(sp, Ibox_pos_tbl[i][0] + x, Ibox_pos_tbl[i][1] + y);
        AddPrim(pOt, sp);
        sp += 2;
    } while (i);
    AddPrim(pOt, &St.Dmode[20][pG->Cbuf_id]);

    if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP || pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
    {
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_UP)
        {
            add_y = -20;
            sel = -1;
        }
        if (pSt->Sub_rtn1 == BOX_STEP_SCROLL_DOWN)
        {
            add_y = 100;
            sel = 5;
        }
        if (pStorage((pSt->Ibox_sel + sel) & 0x3F).Size)
        {
            add_x = 48;
            setUV4(pft4, 40, 60, 120, 60, 40, 90, 120, 90);
        }
        else
        {
            setUV4(pft4, 40, 60, 80, 60, 40, 90, 80, 90);
            add_x = 24;
        }
        setXY4(pft4, pSt->Ibox_pos_x + 146, pSt->Ibox_pos_y + 27 + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + add_x + 147, pSt->Ibox_pos_y + 27 + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + 146, pSt->Ibox_pos_y + 46 + add_y + pSt->Ibox_moxe, pSt->Ibox_pos_x + add_x + 147, pSt->Ibox_pos_y + 46 + add_y + pSt->Ibox_moxe);
        addPrim(pOt2, pft4);
    }
    pft4 += 2;

    i = 5;
    do
    {
        i--;
        if (pStorage((pSt->Ibox_sel + i) & 0x3F).Size)
        {
            add_x = 48;
            setUV4(pft4, 40, i * 30 + 90, 120, i * 30 + 90, 40, i * 30 + 120, 120, i * 30 + 120);
        }
        else
        {
            setUV4(pft4, 40, i * 30 + 90, 80, i * 30 + 90, 40, i * 30 + 120, 80, i * 30 + 120);
            add_x = 24;
        }
        setXY4(pft4, x + 146, y + 27 + i * 20 + pSt->Ibox_moxe, x + add_x + 147, y + 27 + i * 20 + pSt->Ibox_moxe, x + 146, y + 46 + i * 20 + pSt->Ibox_moxe, x + add_x + 147, y + 46 + i * 20 + pSt->Ibox_moxe);
        addPrim(pOt2, pft4);
        pft4 += 2;

        if (pStorage((i + pSt->Ibox_sel) & 0x3F).Id)
        {
            St_disp_name(x + 7, i * 20 + 29 + y + pSt->Ibox_moxe, MOJI_PRI_BACK, pStorage((i + pSt->Ibox_sel) & 0x3F).Id);
        }
        else
        {
            St_disp_name(x + 7, i * 20 + 29 + y + pSt->Ibox_moxe, MOJI_PRI_BACK, ITEM_NO_ITEM);
        }
    } while (i);

    setXY2(lf2, x + 6, y + 7 + (63 - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe, x + 196, y + 7 + (63 - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe);
    if ((ULONG)((pSt->Ibox_sel + 2) & 0x3F) < 5 || ((pSt->Ibox_sel + 2) & 0x3F) == 0x3F)
    {
        AddPrim(pOt, lf2);
    }
    lf2 += 2;

    i = 2;
    do
    {
        i--;
        setXY2(lf2, x + 6, y + 66 + i * 20, x + 196, y + 66 + i * 20);
        if (pSt->Sub_rtn1 != BOX_STEP_LIST)
        {
            setRGB0(lf2, Move_x + 0x50, Move_x + 0x40, Move_x & 0x1F);
        }
        else
        {
            setRGB0(lf2, 0x30, 0x20, 8);
        }
        AddPrim(pOt, lf2);
        lf2 += 2;
    } while (i);
}
