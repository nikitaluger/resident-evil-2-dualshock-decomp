typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef signed short SHORT;
typedef unsigned int ULONG;
typedef signed int LONG;
typedef void VOID;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_FT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    u32 tag;
    u32 data[2];
} DR_MODE;

typedef union {
    POLY_FT4 ft4[2];
    SPRT sp[4];
} ST_POOL_C000;

typedef struct {
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    char pad0[0x4C - 3];
    SHORT Frame_pos_x;
    SHORT Frame_pos_y;
    char pad1[0xE08 - 0x50];
    DR_MODE Dmode[24][2];
} STATUS;

typedef struct {
    u32 Ot0[2][8];
    char pad[0x23F8 - 0x40];
    UCHAR Cbuf_id;
} GLOBAL;

extern STATUS gStatus;
extern u8 gStatus_Sub_rtn1;
extern GLOBAL gGame;
extern s16 Item_icon_x;
extern s16 Item_icon_y;
extern s16 Item_icon_w;
extern s16 Item_icon_h;
extern void addPrimToList(void *ot, void *prim);

#define ST_POOL_0 ((ST_POOL_C000 *)0x8019C000)
#define ST_ITP_SPRT ((SPRT *)0x8019C200)
#define OT_NUM 3
#define GET_STEP_MOVE 2

#define setXY0(p, a, b) do { (p)->x0 = (a); (p)->y0 = (b); } while (0)
#define setXY4(p, a0, b0, a1, b1, a2, b2, a3, b3) do { \
    (p)->x0 = (a0); (p)->y0 = (b0); \
    (p)->x1 = (a1); (p)->y1 = (b1); \
    (p)->x2 = (a2); (p)->y2 = (b2); \
    (p)->x3 = (a3); (p)->y3 = (b3); \
} while (0)
#define AddPrim(ot, p) addPrimToList((ot), (p))

/**
 * Queues the status screen's item primitives: positions the item sprite, and when drawIcon is set also
 * the textured item quad, adding each to gGame's ordering table with the matching Dmode for the active
 * double buffer (gGame.Cbuf_id).
 */
void drawStatusItemPrim(register ULONG drawIcon)
{
    register ULONG* pOt;
    register SPRT* sp;
    register POLY_FT4* pft4;
    register ULONG x;
    register ULONG y;

    pOt = &gGame.Ot0[gGame.Cbuf_id][OT_NUM];
    sp = ST_ITP_SPRT;
    pft4 = ST_POOL_0->ft4;
    x = gStatus.Frame_pos_x + Item_icon_x;
    y = gStatus.Frame_pos_y + Item_icon_y;

    if (gGame.Cbuf_id)
    {
        sp = ST_ITP_SPRT + 1;
    }
    if (drawIcon)
    {
        setXY0(sp, gStatus.Frame_pos_x + 16, gStatus.Frame_pos_y + 10);
    }
    else
    {
        setXY0(sp, gStatus.Frame_pos_x + 50, gStatus.Frame_pos_y + 10);
    }
    AddPrim(pOt, sp);
    AddPrim(pOt, &gStatus.Dmode[18][gGame.Cbuf_id]);

    if (drawIcon)
    {
        if (gGame.Cbuf_id)
        {
            pft4++;
        }
        setXY4(pft4, x, y, x + Item_icon_w, y, x, y + Item_icon_h, x + Item_icon_w, y + Item_icon_h);
        if (gStatus_Sub_rtn1 == GET_STEP_MOVE)
        {
            AddPrim(pOt, pft4);
        }
        AddPrim(pOt, &gStatus.Dmode[7][gGame.Cbuf_id]);
    }
}
