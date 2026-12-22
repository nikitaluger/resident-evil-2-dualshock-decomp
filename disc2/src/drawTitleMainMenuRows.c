/* identical to drawTitleMainMenuRows in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern UCHAR gDrawBufferId[];
extern TITLE_WORK titleWork;
extern ULONG gPadTrigger;
extern USHORT gPadHeld;
extern USHORT gKeyPressed;
extern ULONG gKeyTrigger;
extern ULONG gSystemFlg[];
extern UCHAR D_800CFB99;
extern LONG D_80196F08;


#define GCbuf gDrawBufferId[0]
#define GpOt1 (*(ULONG **)(gDrawBufferId - 0x3B4))
#define Ti titleWork

typedef struct { SHORT y; UCHAR pad[12]; } MOJI_Y_TBL;
extern MOJI_Y_TBL gTitleMojiYTable[];
#define Moji_work_tbl_y(i) (gTitleMojiYTable[(i)].y)

#define CELL_EX_MODE 54
#define GpOt1 (*(ULONG **)(gDrawBufferId - 0x3B4))
#define GCbuf gDrawBufferId[0]
#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
void addPrimitive(ULONG *ot, void *p);

/**
 * Draws the four title main-menu text rows with slide/highlight animation, offsetting the active row
 * during open/close motion and submitting each sprite to the ordering table.
 */
void drawTitleMainMenuRows(ULONG selectedRow, ULONG slideRow, ULONG slideDistance, ULONG opening)
{
    ULONG row;
    ULONG col;
    ULONG movePos;
    UCHAR savedKido;
    CHAR blinkColor;
    SPRT* p;

    if (opening != 0)
    {
        movePos = Ti.Moji_move_cnt;
    }
    else
    {
        movePos = 8 - Ti.Moji_move_cnt;
    }
    for (row = 0; row < 4; row++)
    {
        for (col = 0; col < 2; col++)
        {
            p = &TitleSp(row * 2 + col);
            p->y0 = Moji_work_tbl_y(row * 2 + col);
            p->b0 = 0x80;
            p->g0 = 0x80;
            p->r0 = 0x80;
            if (Ti.Moji_move_cnt != 0)
            {
                if (row == slideRow)
                {
                    if (opening != 0)
                    {
                        p->y0 -= slideDistance * movePos * movePos * movePos * movePos >> 0xC;
                    }
                    else
                    {
                        p->y0 -= slideDistance - (slideDistance * movePos * movePos * movePos * movePos >> 0xC);
                    }
                }
                else
                {
                    savedKido = Ti.Moji_kido;
                    p->b0 = savedKido;
                    p->g0 = savedKido;
                    p->r0 = savedKido;
                }
            }
            if (row == selectedRow)
            {
                if (Ti.Moji_move_cnt == 8)
                {
                    if (col == 0)
                    {
                        TitleSp(row * 2 + col).clut = 0x7F80;
                    }
                    else
                    {
                        TitleSp(row * 2 + col).clut = 0x7F80;
                    }
                }
                else
                {
                    if (col == 0)
                    {
                        TitleSp(row * 2 + col).clut = 0x7F80;
                    }
                    else
                    {
                        TitleSp(row * 2 + col).clut = 0x7F80;
                    }
                    blinkColor = Ti.Disp_cnt + 0x80;
                    p->b0 = blinkColor;
                    p->g0 = blinkColor;
                    p->r0 = blinkColor;
                }
            }
            else
            {
                TitleSp(row * 2 + col).clut = 0x7F8C;
            }
            AddPrim(GpOt1 + 1, p);
            AddPrim(GpOt1 + 1, (void *)&TitleDm(row * 2 + col));
        }
    }
}
