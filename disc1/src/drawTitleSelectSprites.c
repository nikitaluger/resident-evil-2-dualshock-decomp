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
    UCHAR Sub_rtn3;
    UCHAR Stereo_bak;
    UCHAR Sel_mode;
    UCHAR Cur;
    UCHAR Disp_cnt;
    SCHAR Disp_add;
    UCHAR Moji_move_cnt;
    UCHAR Moji_kido;
    UCHAR Moji_kido2;
    UCHAR Rookie_cnt;
    UCHAR Rookie_flg;
    UCHAR Pad_0F;
    USHORT Timer;
    SHORT Kido;
    SHORT Add;
    SHORT Tile_kido;
    SHORT Bg_y;
    SHORT Pad_1A;
    LONG Bg_cnt;
    UCHAR Moji0[0xC];
    UCHAR Moji1[0xC];
    SPRT2* Prim;
    SHORT Fade_val;
    SHORT Fade_add;
    SHORT Fade_val2;
    UCHAR Ex_rtn;
    UCHAR Ex_cur;
} TITLE_WORK;

typedef struct {
    UCHAR pad0[0x40];
    ULONG *pOt0;
    UCHAR pad1[0x2044 - 0x44];
    ULONG *pOt1;
    UCHAR pad2[0x23F8 - 0x2048];
    UCHAR Cbuf_id;
} GLOBAL_MIN;

extern GLOBAL_MIN gGame;
extern TITLE_WORK gTitleMainRoutine;

#define G gGame
#define Ti gTitleMainRoutine
#define GCbuf G.Cbuf_id
#define CELL_SPY_SEL 25

#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) addPrimToList((ot), (void *)(p))
void addPrimToList(ULONG *ot, void *p);

/**
 * Draws the 2x2 grid of title-menu selection sprites starting at CELL_SPY_SEL. Each sprite gets a grey
 * color and a CLUT; the row under the current cursor is highlighted with a brightness that follows the
 * display counter. Both the sprite and its duplicate are queued into the ordering table.
 */
VOID drawTitleSelectSprites(VOID)
{
    register ULONG i;
    register ULONG j;
    register SPRT* pSp;
    CHAR disp_col;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
        }
    }

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            pSp = &TitleSp(i * 2 + CELL_SPY_SEL + j);
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            if (i == Ti.Cur)
            {
                if (j == 0)
                {
                    TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F80;
                }
                else
                {
                    TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F80;
                }
                disp_col = Ti.Disp_cnt + 0x80;
                pSp->b0 = disp_col;
                pSp->g0 = disp_col;
                pSp->r0 = disp_col;
            }
            else
            {
                TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(i * 2 + CELL_SPY_SEL + j));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(i * 2 + CELL_SPY_SEL + j));
        }
    }
}
