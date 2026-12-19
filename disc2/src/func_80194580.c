/* identical to drawTitleSubMenuRows in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern UCHAR D_800CE598[];
extern TITLE_WORK D_80197018;
extern ULONG gPadTrigger;
extern USHORT gPadHeld;
extern USHORT gKeyPressed;
extern ULONG gKeyTrigger;
extern ULONG gSystemFlg[];
extern UCHAR D_800CFB99;
extern LONG D_80196F08;


#define GCbuf D_800CE598[0]
#define GpOt1 (*(ULONG **)(D_800CE598 - 0x3B4))
#define Ti D_80197018

typedef struct { SHORT y; UCHAR pad[12]; } MOJI_Y_TBL;
extern MOJI_Y_TBL D_80196ADE[];
#define Moji_work_tbl_y(i) (D_80196ADE[(i)].y)


#define GCbuf D_800CE598[0]
#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) func_8008F8D0((ot), (void *)(p))
void func_8008F8D0(ULONG *ot, void *p);
#define TI_SUB_ROW_START 0
#define TI_SUB_ROW_BACK 1

/**
 * Draws the title submenu option rows (difficulty/start and back) for the given mode, applies
 * base/highlight colors and CLUT selection, then submits their sprites to OT1.
 */
void func_80194580(LONG Mode)
{
    register ULONG i;
    register ULONG j;
    register LONG k;
    register SPRT* pSp;
    UCHAR kido;
    CHAR disp_col;
    LONG cell;
    LONG ofs;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 8;
            pSp = &TitleSp(i * 2 + cell);
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case TI_SUB_ROW_START:
            if (Ti.Rookie_flg == 1)
            {
                TitleSp(j + 8).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + 10).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + 10).clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                TitleSp(j + 10).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + 8).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + 8).clut = 0x7F80;
                }
                k = 0;
            }
            TitleSp(j + 12).clut = 0x7F8C;
            break;
        case TI_SUB_ROW_BACK:
            TitleSp(j + 8).clut = 0x7F8C;
            TitleSp(j + 10).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + 12).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + 12).clut = 0x7F8C;
            }
            k = 2;
            break;
        }
    }
    pSp = &TitleSp(k * 2 + 8);
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 8;
            AddPrim(GpOt1 + 1, (void *)&TitleSp(ofs + c3));
            AddPrim(GpOt1 + 1, (void *)&TitleDm(ofs + c3));
        }
    }
}
