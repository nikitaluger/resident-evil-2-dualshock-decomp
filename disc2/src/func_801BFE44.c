/* identical to func_801BFE44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

#define SetSprt(p) func_8008FA9C((void *)(p))
#define SetSemiTrans(p, s) func_8008F984((void *)(p), (s))
#define GetTPage(a, b, c, d) func_8008F7A4((a), (b), (c), (d))
#define SetDrawMode(p, a, b, t, r) func_80091264((void *)(p), (a), (b), (t), (r))

void func_8008FA9C(void *p);
void func_8008F984(void *p, s32 s);
USHORT func_8008F7A4(s32, s32, s32, s32);
void func_80091264(void *p, s32, s32, s32, void *);

VOID func_801BFE44(VOID)
{
    ULONG cb;
    ULONG k;
    SELECT* pW = &Select_wk;
    SPRT* pSp;
    UCHAR* pDr;

    for (cb = 0; cb < 2; cb++)
    {
        for (k = 0; k < 8; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0x808080;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        for (k = 8; k < 10; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        for (k = 10; k < 12; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0;
            pSp->x0 = Select_sprt_def[k].X;
            pSp->y0 = Select_sprt_def[k].Y;
            pSp->w = Select_sprt_def[k].W;
            pSp->h = Select_sprt_def[k].H;
            pSp->u0 = Select_sprt_def[k].U;
            pSp->v0 = Select_sprt_def[k].V;
            pSp->clut = 0x7BC0;
            SetSprt(pSp);
            SetSemiTrans(pSp, Select_sprt_def[k].Abr);
            SetDrawMode(pDr, 0, 0, GetTPage(1, Select_sprt_def[k].Tp, 640, 256), NULL);
        }

        for (k = 12; k < 18; k++)
        {
            pSp = &pW->Prim[k].Sp[cb];
            pDr = &pW->Prim[k].Dm[cb];
            *(ULONG*)&pSp->r0 = 0x808080;
            pSp->x0 = Select_sprt_pos[k - 12].X;
            pSp->y0 = Select_sprt_pos[k - 12].Y;
            pSp->clut = 0x7C00;
            SetSprt(pSp);
            SetSemiTrans(pSp, 0);
            SetDrawMode(pDr, 0, 0, GetTPage(1, 0, 640, 256), NULL);
        }
    }
}
