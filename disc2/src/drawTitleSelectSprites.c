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

extern GLOBAL_MIN gGpuWork;
extern TITLE_WORK titleWork;

#define G gGpuWork
#define Ti titleWork
#define GCbuf G.Cbuf_id
#define CELL_SPY_SEL 25

#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
void addPrimitive(ULONG *ot, void *p);

/**
 * Queues the 2x2 block of title-screen selection sprites (cells 25-28) and
 * their display-matrix quads into the title ordering table.  The two cells of
 * the current selection row get the highlighted clut and a brightness driven by
 * the title's display counter; the other cells keep the dim colour.
 */
VOID drawTitleSelectSprites(VOID)
{
    register ULONG row;
    register ULONG col;
    register SPRT* pSp;
    CHAR brightness;

    for (row = 0; row < 2; row++)
    {
        for (col = 0; col < 2; col++)
        {
        }
    }

    for (row = 0; row < 2; row++)
    {
        for (col = 0; col < 2; col++)
        {
            pSp = &TitleSp(row * 2 + CELL_SPY_SEL + col);
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            if (row == Ti.Cur)
            {
                if (col == 0)
                {
                    TitleSp(row * 2 + CELL_SPY_SEL + col).clut = 0x7F80;
                }
                else
                {
                    TitleSp(row * 2 + CELL_SPY_SEL + col).clut = 0x7F80;
                }
                brightness = Ti.Disp_cnt + 0x80;
                pSp->b0 = brightness;
                pSp->g0 = brightness;
                pSp->r0 = brightness;
            }
            else
            {
                TitleSp(row * 2 + CELL_SPY_SEL + col).clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(row * 2 + CELL_SPY_SEL + col));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(row * 2 + CELL_SPY_SEL + col));
        }
    }
}
