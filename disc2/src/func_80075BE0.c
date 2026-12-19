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

extern STATUS D_800D5BA8;
extern u8 D_800D5BAA;
extern GLOBAL D_800CC1A0;
extern s16 D_800DCB5C;
extern s16 D_800DCB5E;
extern s16 D_800D77EC;
extern s16 D_800D77F6;
extern void func_8008F8D0(void *ot, void *prim);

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
#define AddPrim(ot, p) func_8008F8D0((ot), (p))

void func_80075BE0(register ULONG type)
{
    register ULONG* pOt;
    register SPRT* sp;
    register POLY_FT4* pft4;
    register ULONG x;
    register ULONG y;

    pOt = &D_800CC1A0.Ot0[D_800CC1A0.Cbuf_id][OT_NUM];
    sp = ST_ITP_SPRT;
    pft4 = ST_POOL_0->ft4;
    x = D_800D5BA8.Frame_pos_x + D_800DCB5C;
    y = D_800D5BA8.Frame_pos_y + D_800DCB5E;

    if (D_800CC1A0.Cbuf_id)
    {
        sp = ST_ITP_SPRT + 1;
    }
    if (type)
    {
        setXY0(sp, D_800D5BA8.Frame_pos_x + 16, D_800D5BA8.Frame_pos_y + 10);
    }
    else
    {
        setXY0(sp, D_800D5BA8.Frame_pos_x + 50, D_800D5BA8.Frame_pos_y + 10);
    }
    AddPrim(pOt, sp);
    AddPrim(pOt, &D_800D5BA8.Dmode[18][D_800CC1A0.Cbuf_id]);

    if (type)
    {
        if (D_800CC1A0.Cbuf_id)
        {
            pft4++;
        }
        setXY4(pft4, x, y, x + D_800D77EC, y, x, y + D_800D77F6, x + D_800D77EC, y + D_800D77F6);
        if (D_800D5BAA == GET_STEP_MOVE)
        {
            AddPrim(pOt, pft4);
        }
        AddPrim(pOt, &D_800D5BA8.Dmode[7][D_800CC1A0.Cbuf_id]);
    }
}
