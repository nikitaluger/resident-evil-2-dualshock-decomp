/* identical to func_80190D34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR Sound_mode;
} GLOBAL_MIN;

typedef struct {
    SHORT y;
    UCHAR pad[12];
} MOJI_Y_TBL;

extern GLOBAL_MIN gGpuWork;
extern TITLE_WORK titleWork;
extern MOJI_Y_TBL gTitleMojiYTable[];

#define G gGpuWork
#define Ti titleWork
#define GCbuf G.Cbuf_id
#define Moji_work_tbl gTitleMojiYTable
#define CELL_EX_MENU 42
#define CELL_EX_SLIDE 50

#define TitlePrim (Ti.Prim)
#define TitleSp(cell) (TitlePrim[(cell)].Sp[G.Cbuf_id])
#define TitleDm(cell) (TitlePrim[(cell)].Dm[G.Cbuf_id])
#define pTitleSp(cell) (ti->Prim[(cell)].Sp[G.Cbuf_id])
#define pTitleDm(cell) (ti->Prim[(cell)].Dm[G.Cbuf_id])
#define pTitlePrim(cell, buf) (ti->Prim[(cell)].Sp[(buf)])
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
void addPrimitive(ULONG *ot, void *p);

/**
 * Draws the title-screen text sprites: the sliding EX caption when Pass_mask bit 0 is set, and the
 * animated menu characters when bit 1 is set, applying each cell's fade colour, position offset and
 * CLUT before linking it into the title ordering table.
 */
VOID drawTitleMoji(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
    register ULONG i;
    ULONG j;
    TITLE_WORK* ti = &Ti;
    register ULONG Cnt;
    LONG disp_fp;
    LONG quotient;
    SHORT coord;
    register SPRT* pSp;

    if ((Pass_mask & 1) != 0)
    {
        if (Ti.Timer != 0)
        {
            Ti.Timer--;
            disp_fp = Ti.Timer * (Ti.Timer << 7);
            TitleSp(CELL_EX_SLIDE).x0 = -(quotient = disp_fp / 1024);
            coord = quotient;
            TitleSp(CELL_EX_SLIDE + 1).x0 = 188 - (disp_fp / 1024);
            TitleSp(CELL_EX_SLIDE + 2).x0 = coord;
            {
                ULONG address = G.Cbuf_id * 5UL;
                ULONG base;
                ULONG negative;
                USHORT timer;

                do
                {
                    base = (ULONG)&TitlePrim[CELL_EX_SLIDE + 3];
                    address <<= 2;
                    negative = -address;
                    address = base - negative;
                    ((SPRT*)address)->x0 = quotient + 188;
                    timer = Ti.Timer;
                } while (0);
                if (!timer)
                {
                    for (i = 0; i < 4; i++)
                    {
                        pTitleSp(CELL_EX_SLIDE + i).x0 = pTitlePrim(CELL_EX_SLIDE + i, G.Cbuf_id ^ 1).x0;
                    }
                }
            }
            for (i = 0; i < 4; i++)
            {
                pTitleSp(CELL_EX_SLIDE + i).r0 = pTitleSp(CELL_EX_SLIDE + i).g0 = pTitleSp(CELL_EX_SLIDE + i).b0 = 0x80;
            }
        }
        else
        {
            if (TitleSp(CELL_EX_SLIDE + 2).r0 != 0)
            {
                for (i = 0; i < 2; i++)
                {
                    pTitleSp(CELL_EX_SLIDE + 2 + i).r0 -= 8;
                    pTitleSp(CELL_EX_SLIDE + 2 + i).g0 = pTitleSp(CELL_EX_SLIDE + 2 + i).b0 = pTitleSp(CELL_EX_SLIDE + 2 + i).r0;
                    pTitlePrim(CELL_EX_SLIDE + 2 + i, G.Cbuf_id ^ 1).r0 -= 8;
                }
            }
        }
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 1));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 2));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 3));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleDm(CELL_EX_SLIDE));
    }

    if ((ti->Timer == 0) && ((Pass_mask & 2) != 0))
    {
        if (Disp_dir != 0)
        {
            Cnt = ti->Moji_move_cnt;
        }
        else
        {
            Cnt = 8 - ti->Moji_move_cnt;
        }
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 2; j++)
            {
                pSp = &pTitleSp(i * 2 + CELL_EX_MENU + j);
                pSp->y0 = Moji_work_tbl[i * 2 + CELL_EX_MENU + j].y;

                pSp->r0 = pSp->g0 = pSp->b0 = 0x80;

                if (ti->Moji_move_cnt != 0)
                {
                    if (i == Cur)
                    {
                        if (Disp_dir != 0)
                        {
                            pSp->y0 -= Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                        else
                        {
                            pSp->y0 -= Disp_dist - Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                    }
                    else
                    {
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Moji_kido;
                    }
                }

                if (i == Cur)
                {
                    if (ti->Moji_move_cnt == 8)
                    {
                        if (j == 0)
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        else
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                    }
                    else
                    {
                        if (j == 0)
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        else
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Disp_cnt - 0x80;
                    }
                }
                else
                {
                    TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F8C;
                }

                AddPrim(G.pOt1 + 1, (VOID*)pSp);
                AddPrim(G.pOt1 + 1, (VOID*)&pTitleDm(i * 2 + CELL_EX_MENU + j));
            }
        }
    }
}
