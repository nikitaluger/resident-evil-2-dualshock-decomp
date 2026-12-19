/* identical to func_80191400 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern ULONG D_800CE300;
extern USHORT D_800CE304;
extern USHORT D_800CE306;
extern ULONG D_800CE310;
extern ULONG D_800CFB74[];
extern UCHAR D_800CFB99;
extern LONG D_80196F08;


#define GCbuf D_800CE598[0]
#define GpOt1 (*(ULONG **)(D_800CE598 - 0x3B4))
#define Ti D_80197018
#define CELL_EX_MODE 54
#define PAD_LEFT 0x8000
#define PAD_RIGHT 0x2000
#define PAD_UP 0x1000
#define PAD_DOWN 0x4000
#define PAD_START 0x0800
#define KEY_CONFIRM 0x1000
#define KEY_CANCEL 0x2000
#define SYS_NEW_GAME (1UL << 17)
#define SYS_PAD_REPEAT (1UL << 31)

#define KeyPressPad1(mask) (Padd1 & (mask))
#define KeyTrgPad1(mask) (Padd1_trg & (mask))
#define KeyPress(mask) (Key_trg & (mask))
#define KeyTrgPad(mask) (GpOt0 & (mask))
#define SysFlag(mask) (System_flg[0] & (mask))

#define SoundEffect(a, b, c, d) func_8005BA28(((a) * 0x1000000UL) + ((b) * 0x10000UL) + ((c) * 0x100UL), 0)
#define Pad_vib_set0(a, b) func_8003947C((a), (b))
#define Pad_vib_set1(a, b, c) func_80039514((a), (b), (c))
#define Pad_vib_fade_set(a, b, c, d) func_800395B8((a), (b), (c), (d))
#define Title_disp_flicker() func_8019640C()
#define Title_fade_wait(x) func_80191670((x))
#define Title_mode_disp(a, b) func_80191418((a), (b))
#define Title_moji_disp(a, b, c, d) func_80190D34((a), (b), (c), (d))

void func_8003947C(s32, s32);
void func_80039514(s32, s32, s32);
void func_800395B8(s32, s32, s32, s32);
s32 func_8005BA28(s32, s32);
void func_80191418(s32, s32);
void func_80190D34(s32, s32, s32, s32);
void func_8019640C(void);
s32 func_80191670(s32);

#define TI_EX_MODE_FLG D_80196F08
#define CELL_SPY_SEL 25
#define TitlePrim (Ti.Prim)
#define pTitlePrim(cell, buf) (ti->Prim[(cell)].Sp[(buf)])


#define CELL_EX_MODE 54
#define CELL_EX_START 60
#define TI_SUB_ROW_START 0
#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define pTitleSp(cell) (ti->Prim[(cell)].Sp[GCbuf])
#define pTitleDm(cell) (ti->Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) func_8008F8D0((ot), (void *)(p))
void func_8008F8D0(ULONG *ot, void *p);

void func_80191418(LONG Mode, LONG Sel_no)
{
    register ULONG i;
    register ULONG j;
    UCHAR kido2;
    CHAR disp_col;
    SPRT* pPrim;
    TITLE_WORK* ti;

    ti = &Ti;
    for (j = 0; j < 4; j++)
    {
        for (i = 0; i < 2; i++)
        {
            kido2 = ti->Moji_kido2;
            pPrim = &pTitleSp(j * 2 + CELL_EX_MODE + i);
            pPrim->b0 = ti->Moji_kido2;
            pPrim->g0 = kido2;
            pPrim->r0 = kido2;
            TitleSp(j * 2 + i + CELL_EX_MODE).clut = 0x7F8C;
            AddPrim(GpOt1 + 1, (void *)&pTitleSp(j * 2 + CELL_EX_MODE + i));
            AddPrim(GpOt1 + 1, (void *)&pTitleDm(j * 2 + CELL_EX_MODE + i));
        }
    }
    if (Mode != TI_SUB_ROW_START)
    {
        TitleSp(CELL_EX_START).clut = 0x7F80;
        pPrim = &pTitleSp(CELL_EX_START);
    }
    else
    {
        TitleSp(Sel_no * 2 + CELL_EX_MODE).clut = 0x7F80;
        pPrim = &pTitleSp(Sel_no * 2 + CELL_EX_MODE);
    }
    disp_col = ti->Moji_kido2 + ti->Disp_cnt;
    pPrim->b0 = disp_col;
    pPrim->g0 = disp_col;
    pPrim->r0 = disp_col;
}
