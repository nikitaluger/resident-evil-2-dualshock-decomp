/* identical to initSelectScreenSprites in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern SELECT g_selectWork;
extern S_MOJI_TBL D_801C2AF0[12];
extern SELECT_XY D_801C3AE8[6];

#define Select_wk g_selectWork
#define Select_sprt_def D_801C2AF0
#define Select_sprt_pos D_801C3AE8

#define SetSprt(p) func_8008FA9C((void *)(p))
#define SetSemiTrans(p, s) setSemiTrans((void *)(p), (s))
#define GetTPage(a, b, c, d) getTPage((a), (b), (c), (d))
#define SetDrawMode(p, a, b, t, r) setDrawMode((void *)(p), (a), (b), (t), (r))

void func_8008FA9C(void *p);
void setSemiTrans(void *p, s32 s);
USHORT getTPage(s32, s32, s32, s32);
void setDrawMode(void *p, s32, s32, s32, void *);

/**
 * Initializes the select-screen sprite and draw-mode primitives for both display buffers, copying
 * positions, sizes, UVs, and texture page settings from the select sprite tables.
 */
VOID initSelectScreenSprites(VOID)
{
    ULONG bufferIndex;
    ULONG spriteIndex;
    SELECT* work = &Select_wk;
    SPRT* sprt;
    UCHAR* drawMode;

    for (bufferIndex = 0; bufferIndex < 2; bufferIndex++)
    {
        for (spriteIndex = 0; spriteIndex < 8; spriteIndex++)
        {
            sprt = &work->Prim[spriteIndex].Sp[bufferIndex];
            drawMode = &work->Prim[spriteIndex].Dm[bufferIndex];
            *(ULONG*)&sprt->r0 = 0x808080;
            sprt->x0 = Select_sprt_def[spriteIndex].X;
            sprt->y0 = Select_sprt_def[spriteIndex].Y;
            sprt->w = Select_sprt_def[spriteIndex].W;
            sprt->h = Select_sprt_def[spriteIndex].H;
            sprt->u0 = Select_sprt_def[spriteIndex].U;
            sprt->v0 = Select_sprt_def[spriteIndex].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[spriteIndex].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[spriteIndex].Tp, 640, 256), NULL);
        }

        for (spriteIndex = 8; spriteIndex < 10; spriteIndex++)
        {
            sprt = &work->Prim[spriteIndex].Sp[bufferIndex];
            drawMode = &work->Prim[spriteIndex].Dm[bufferIndex];
            *(ULONG*)&sprt->r0 = 0;
            sprt->x0 = Select_sprt_def[spriteIndex].X;
            sprt->y0 = Select_sprt_def[spriteIndex].Y;
            sprt->w = Select_sprt_def[spriteIndex].W;
            sprt->h = Select_sprt_def[spriteIndex].H;
            sprt->u0 = Select_sprt_def[spriteIndex].U;
            sprt->v0 = Select_sprt_def[spriteIndex].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[spriteIndex].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[spriteIndex].Tp, 640, 256), NULL);
        }

        for (spriteIndex = 10; spriteIndex < 12; spriteIndex++)
        {
            sprt = &work->Prim[spriteIndex].Sp[bufferIndex];
            drawMode = &work->Prim[spriteIndex].Dm[bufferIndex];
            *(ULONG*)&sprt->r0 = 0;
            sprt->x0 = Select_sprt_def[spriteIndex].X;
            sprt->y0 = Select_sprt_def[spriteIndex].Y;
            sprt->w = Select_sprt_def[spriteIndex].W;
            sprt->h = Select_sprt_def[spriteIndex].H;
            sprt->u0 = Select_sprt_def[spriteIndex].U;
            sprt->v0 = Select_sprt_def[spriteIndex].V;
            sprt->clut = 0x7BC0;
            SetSprt(sprt);
            SetSemiTrans(sprt, Select_sprt_def[spriteIndex].Abr);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, Select_sprt_def[spriteIndex].Tp, 640, 256), NULL);
        }

        for (spriteIndex = 12; spriteIndex < 18; spriteIndex++)
        {
            sprt = &work->Prim[spriteIndex].Sp[bufferIndex];
            drawMode = &work->Prim[spriteIndex].Dm[bufferIndex];
            *(ULONG*)&sprt->r0 = 0x808080;
            sprt->x0 = Select_sprt_pos[spriteIndex - 12].X;
            sprt->y0 = Select_sprt_pos[spriteIndex - 12].Y;
            sprt->clut = 0x7C00;
            SetSprt(sprt);
            SetSemiTrans(sprt, 0);
            SetDrawMode(drawMode, 0, 0, GetTPage(1, 0, 640, 256), NULL);
        }
    }
}
