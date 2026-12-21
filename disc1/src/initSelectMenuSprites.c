#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;
typedef char CHAR;
typedef signed char SCHAR;

typedef struct {
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT w, h;
} SPRT;

typedef struct {
    SPRT Sp[2];
    UCHAR Dm[2][0xC];
} SPRT2;

typedef struct {
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    SPRT2 Prim[30];
    SCHAR Cursor_no;
    UCHAR Blink_cnt;
    UCHAR Blink_dir;
    UCHAR Flg;
    UCHAR *pHeap;
    void *pMoji;
} SELECT;

typedef struct {
    SHORT X;
    SHORT Y;
    SHORT W;
    SHORT H;
    UCHAR U;
    UCHAR V;
    UCHAR Abr;
    UCHAR Tp;
} S_MOJI_TBL;

typedef struct {
    SHORT X;
    SHORT Y;
} SELECT_XY;

extern SELECT D_801C3B90;
extern S_MOJI_TBL D_801C2AF0[12];
extern SELECT_XY D_801C3AE8[6];

#define Select_wk D_801C3B90
#define Select_sprt_def D_801C2AF0
#define Select_sprt_pos D_801C3AE8

#define SetSprt(p) initSprtTexPrim((void *)(p))
#define SetSemiTrans(p, s) setPrimSemiTrans((void *)(p), (s))
#define GetTPage(a, b, c, d) getTPage((a), (b), (c), (d))
#define SetDrawMode(p, a, b, t, r) initDrawModePrim((void *)(p), (a), (b), (t), (r))

void initSprtTexPrim(void *p);
void setPrimSemiTrans(void *p, s32 s);
USHORT getTPage(s32, s32, s32, s32);
void initDrawModePrim(void *p, s32, s32, s32, void *);

/**
 * Initializes the select-menu sprite and draw-mode primitives for both display buffers from sprite
 * definition and position tables.
 */
VOID initSelectMenuSprites(VOID)
{
    ULONG buf;
    ULONG i;
    SELECT* work = &Select_wk;
    SPRT* sprt;
    UCHAR* drawMode;

    for (buf = 0; buf < 2; buf++)
    {
        for (i = 0; i < 8; i++)
        {
            sprt = &work->Prim[i].Sp[buf];
            drawMode = &work->Prim[i].Dm[buf];
            *(ULONG*)&sprt->r0 = 0x808080;
            sprt->x0 = Select_sprt_def[i].X;
            sprt->y0 = Select_sprt_def[i].Y;
            sprt->w = Select_sprt_def[i].W;
            sprt->h = Select_sprt_def[i].H;
            sprt->u0 = Select_sprt_def[i].U;
            sprt->v0 = Select_sprt_def[i].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[i].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[i].Tp, 640, 256), NULL);
        }

        for (i = 8; i < 10; i++)
        {
            sprt = &work->Prim[i].Sp[buf];
            drawMode = &work->Prim[i].Dm[buf];
            *(ULONG*)&sprt->r0 = 0;
            sprt->x0 = Select_sprt_def[i].X;
            sprt->y0 = Select_sprt_def[i].Y;
            sprt->w = Select_sprt_def[i].W;
            sprt->h = Select_sprt_def[i].H;
            sprt->u0 = Select_sprt_def[i].U;
            sprt->v0 = Select_sprt_def[i].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[i].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[i].Tp, 640, 256), NULL);
        }

        for (i = 10; i < 12; i++)
        {
            sprt = &work->Prim[i].Sp[buf];
            drawMode = &work->Prim[i].Dm[buf];
            *(ULONG*)&sprt->r0 = 0;
            sprt->x0 = Select_sprt_def[i].X;
            sprt->y0 = Select_sprt_def[i].Y;
            sprt->w = Select_sprt_def[i].W;
            sprt->h = Select_sprt_def[i].H;
            sprt->u0 = Select_sprt_def[i].U;
            sprt->v0 = Select_sprt_def[i].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[i].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[i].Tp, 640, 256), NULL);
        }

        for (i = 12; i < 18; i++)
        {
            sprt = &work->Prim[i].Sp[buf];
            drawMode = &work->Prim[i].Dm[buf];
            *(ULONG*)&sprt->r0 = 0x808080;
            sprt->x0 = Select_sprt_pos[i - 12].X;
            sprt->y0 = Select_sprt_pos[i - 12].Y;
            sprt->clut = 0x7C00;
            SetSprt(sprt);
            SetSemiTrans(sprt, 0);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, 0, 640, 256), NULL);
        }
    }
}
