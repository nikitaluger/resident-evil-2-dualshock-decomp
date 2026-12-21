/* identical to updateSelectScreenCursor in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR pad0[0x40];
    ULONG *pOt0;
    ULONG Ot1[2][1024];
    ULONG *pOt1;
    UCHAR pad2[0x23F8 - 0x2048];
    UCHAR Cbuf_id;
    UCHAR Sound_mode;
} GLOBAL_MIN;

extern GLOBAL_MIN gGpuWork;
extern SELECT g_selectWork;
extern USHORT D_801C3B00[4][2];

#define G gGpuWork
#define Select_wk g_selectWork
#define Select_cur_x D_801C3B00
#define SELECT_FLG_ROTATING 1
#define SELECT_FLG_LOCK_CURSOR0 2
#define SELECT_FLG_LOCK_CURSOR3 4

#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
#define SetSemiTrans(p, s) setSemiTrans((p), (s))
#define GetTPage(a, b, c, d) getTPage((a), (b), (c), (d))
#define SetDrawMode(p, a, b, t, r) setDrawMode((p), (a), (b), (t), (r))

void addPrimitive(void *ot, void *p);
void setSemiTrans(void *p, s32 s);
USHORT getTPage(s32, s32, s32, s32);
void setDrawMode(void *p, s32, s32, s32, void *);
void drawSelectScreenSprites(SELECT *pSel);

/**
 * Draws the select screen's cursor and menu sprites into the ordering table and advances the cursor
 * blink; the blink is reset while the screen is rotating. For the locked cursor positions it skips the
 * sprite, and it finishes by running the screen's remaining draw step (drawSelectScreenSprites).
 */
VOID updateSelectScreenCursor(VOID)
{
    register SELECT* pSel = &Select_wk;
    ULONG k;
    ULONG cb;
    SPRT* pSp;
    SPRT2* pPrim;
    UCHAR* pDr;

    for (k = 0; k < 8; k++)
    {
        pPrim = &pSel->Prim[k];
        cb = G.Cbuf_id;
        pSp = &pPrim->Sp[cb];
        pDr = &pPrim->Dm[cb];
        pSp->r0 = pSp->g0 = pSp->b0 = 0x80;
        AddPrim(&G.Ot1[G.Cbuf_id][2], pSp);
        AddPrim(&G.Ot1[G.Cbuf_id][2], pDr);
    }

    for (k = 10; k < 12; k++)
    {
        pPrim = &pSel->Prim[k];
        cb = G.Cbuf_id;
        pSp = &pPrim->Sp[cb];
        pDr = &pPrim->Dm[cb];
        pSp->r0 = pSp->g0 = pSp->b0 = 0;
        AddPrim(&G.Ot1[G.Cbuf_id][3], pSp);
        AddPrim(&G.Ot1[G.Cbuf_id][3], pDr);
    }

    if (Select_wk.Main_rtn <= 2)
    {
        if ((pSel->Flg & SELECT_FLG_ROTATING) != 0)
        {
            pSel->Blink_cnt = 0;
            pSel->Blink_dir = 0;
        }
        else
        {
            if (pSel->Blink_dir == 0)
            {
                pSel->Blink_cnt += 8;
                if (pSel->Blink_cnt == 0x80)
                {
                    pSel->Blink_dir = 1 - pSel->Blink_dir;
                }
            }
            else
            {
                pSel->Blink_cnt -= 8;
                if (pSel->Blink_cnt == 0)
                {
                    pSel->Blink_dir = 1 - pSel->Blink_dir;
                }
            }

            for (k = 8; k < 10; k++)
            {
                if (k == 8)
                {
                    if (Select_wk.Cursor_no == 1 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR0))
                    {
                        continue;
                    }
                    if (Select_wk.Cursor_no == 0 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR3))
                    {
                        continue;
                    }
                }
                else
                {
                    if (Select_wk.Cursor_no == 2 && (pSel->Flg & SELECT_FLG_LOCK_CURSOR3))
                    {
                        continue;
                    }
                }
                cb = G.Cbuf_id;
                pSp = &pSel->Prim[k].Sp[cb];
                pDr = &pSel->Prim[k].Dm[cb];
                pSp->r0 = pSp->g0 = pSp->b0 = pSel->Blink_cnt;
                pSp->x0 = Select_cur_x[pSel->Cursor_no][k - 8];
                SetSemiTrans(pSp, 1);
                SetDrawMode(pDr, 0, 0, GetTPage(1, 1, 640, 256), NULL);
                AddPrim(&G.Ot1[G.Cbuf_id][2], pSp);
                AddPrim(&G.Ot1[G.Cbuf_id][2], pDr);
            }
        }
    }

    drawSelectScreenSprites(pSel);
}
