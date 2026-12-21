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

extern UCHAR gCbufId[];
extern TITLE_WORK gTitleMainRoutine;
extern ULONG gPadTrigger;
extern USHORT gPadHeld;
extern USHORT gKeyPressed;
extern ULONG gKeyTrigger;
extern ULONG gSystemFlg[];
extern UCHAR D_800CFB99;
extern LONG D_80196F08;


#define GCbuf gCbufId[0]
#define GpOt1 (*(ULONG **)(gCbufId - 0x3B4))
#define Ti gTitleMainRoutine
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

#define SoundEffect(a, b, c, d) stageSoundEffect(((a) * 0x1000000UL) + ((b) * 0x10000UL) + ((c) * 0x100UL), 0)
#define Pad_vib_set0(a, b) padVibSet0((a), (b))
#define Pad_vib_set1(a, b, c) padVibSet1((a), (b), (c))
#define Pad_vib_fade_set(a, b, c, d) padVibFadeSet((a), (b), (c), (d))
#define Title_disp_flicker() updateTitleMenuBlink()
#define Title_fade_wait(x) titleFadeWait((x))
#define Title_mode_disp(a, b) updateTitleExModeDisp((a), (b))
#define Title_moji_disp(a, b, c, d) titleMojiDisp((a), (b), (c), (d))

void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
s32 stageSoundEffect(s32, s32);
void updateTitleExModeDisp(s32, s32);
void titleMojiDisp(s32, s32, s32, s32);
void updateTitleMenuBlink(void);
s32 titleFadeWait(s32);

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
#define AddPrim(ot, p) addPrimToList((ot), (void *)(p))
void addPrimToList(ULONG *ot, void *p);

/**
 * Draws the EX-options submenu text: fills both buffer copies of the four EX-mode cells with the
 * current blink colour, links them into the ordering table, then highlights the active cell (the
 * selected option, or a fixed cell when the cursor is not on the first row) with a brighter palette
 * and the flicker colour.
 */
void updateTitleExModeDisp(LONG Mode, LONG Sel_no)
{
    register ULONG copy;
    register ULONG slot;
    UCHAR blink;
    CHAR flicker;
    SPRT* sprt;
    TITLE_WORK* ti;

    ti = &Ti;
    for (slot = 0; slot < 4; slot++)
    {
        for (copy = 0; copy < 2; copy++)
        {
            blink = ti->Moji_kido2;
            sprt = &pTitleSp(slot * 2 + CELL_EX_MODE + copy);
            sprt->b0 = ti->Moji_kido2;
            sprt->g0 = blink;
            sprt->r0 = blink;
            TitleSp(slot * 2 + copy + CELL_EX_MODE).clut = 0x7F8C;
            AddPrim(GpOt1 + 1, (void *)&pTitleSp(slot * 2 + CELL_EX_MODE + copy));
            AddPrim(GpOt1 + 1, (void *)&pTitleDm(slot * 2 + CELL_EX_MODE + copy));
        }
    }
    if (Mode != TI_SUB_ROW_START)
    {
        TitleSp(CELL_EX_START).clut = 0x7F80;
        sprt = &pTitleSp(CELL_EX_START);
    }
    else
    {
        TitleSp(Sel_no * 2 + CELL_EX_MODE).clut = 0x7F80;
        sprt = &pTitleSp(Sel_no * 2 + CELL_EX_MODE);
    }
    flicker = ti->Moji_kido2 + ti->Disp_cnt;
    sprt->b0 = flicker;
    sprt->g0 = flicker;
    sprt->r0 = flicker;
}
