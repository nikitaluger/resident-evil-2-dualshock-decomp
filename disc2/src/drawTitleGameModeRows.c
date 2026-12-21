/* identical to drawTitleGameModeRows in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern MOJI_Y_TBL D_80196ADE[];
#define Moji_work_tbl_y(i) (D_80196ADE[(i)].y)


#define GCbuf gDrawBufferId[0]
#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
void addPrimitive(ULONG *ot, void *p);
#define TI_SUB_ROW_START 0
#define TI_SUB_ROW_BACK 1


#define MOJI_GAME_MODE_NUM 2
#define CELL_GAME_MODE 14
#define TI_GM_ROW_ARRANGE 0
#define TI_GM_ROW_BACK 1

/**
 * Draws the title-screen game mode menu rows, applying normal/highlight CLUTs and brightness for the
 * selected row, then submits their sprites to the OT.
 */
void drawTitleGameModeRows(ULONG mode)
{
    register ULONG i;
    register ULONG j;
    register ULONG k;
    register SPRT* sprite;
    UCHAR baseKido;
    CHAR cursorKido;
    LONG cell;
    LONG rowOffset;

    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_GAME_MODE;
            sprite = &TitleSp(i * 2 + cell);
            baseKido = Ti.Moji_kido2;
            sprite->b0 = baseKido;
            sprite->g0 = baseKido;
            sprite->r0 = baseKido;
        }
    }
    for (j = 0; j < 2; j++)
    {
        switch (mode)
        {
        case TI_GM_ROW_ARRANGE:
            if (j == 0)
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            k = TI_GM_ROW_ARRANGE;
            TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F8C;
            break;
        case TI_GM_ROW_BACK:
            TitleSp(j + CELL_GAME_MODE).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            k = TI_GM_ROW_BACK;
            break;
        }
    }
    sprite = &TitleSp(k * 2 + CELL_GAME_MODE);
    cursorKido = Ti.Moji_kido2 + Ti.Disp_cnt;
    sprite->b0 = cursorKido;
    sprite->g0 = cursorKido;
    sprite->r0 = cursorKido;
    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0, rowOffset = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_GAME_MODE;
            AddPrim(GpOt1 + 1, (void *)&TitleSp(rowOffset + c3));
            AddPrim(GpOt1 + 1, (void *)&TitleDm(rowOffset + c3));
        }
    }
}
