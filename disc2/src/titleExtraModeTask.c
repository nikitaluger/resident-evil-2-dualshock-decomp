/* identical to titleExtraModeTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;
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

extern TITLE_WORK titleWork;
extern ULONG padTrigger;
extern USHORT gItemGetSequenceActive;
extern USHORT pad1Trigger;
extern ULONG gKeyTrigger;
extern ULONG gSysFlag[];
extern UCHAR gExtraModeOpenLevel;
extern LONG D_80196F20;

#define Ti titleWork
#define GpOt0 padTrigger
#define Padd1 gItemGetSequenceActive
#define Padd1_trg pad1Trigger
#define Key_trg gKeyTrigger
#define System_flg gSysFlag
#define Open_level gExtraModeOpenLevel

#define TI_SUB_ROW_START 0
#define TI_EX_ROW_GAME 1
#define TI_MAIN_GAME 3
#define TI_EX_SEL_INPUT 1
#define TI_EX_MODE_INIT 0
#define TI_EX_MODE_OPEN 1
#define TI_EX_MODE_INPUT 2
#define TI_EX_MODE_CLOSE 3
#define TI_EX_MODE_FADE 4
#define TI_EX_MODE_START 5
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

#define SoundEffect(a, b, c, d) soundEffect(((a) * 0x1000000UL) + ((b) * 0x10000UL) + ((c) * 0x100UL), 0)
#define Pad_vib_set0(a, b) padVibSet0((a), (b))
#define Pad_vib_set1(a, b, c) padVibSet1((a), (b), (c))
#define Pad_vib_fade_set(a, b, c, d) padVibFadeSet((a), (b), (c), (d))
#define Title_disp_flicker() updateTitleAnimCounter()
#define Title_fade_wait(x) updateTitleFade((x))
#define Title_mode_disp(a, b) drawTitleModeMenu((a), (b))
#define Title_moji_disp(a, b, c, d) drawTitleMoji((a), (b), (c), (d))

void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
s32 soundEffect(s32, s32);
void drawTitleModeMenu(s32, s32);
void drawTitleMoji(s32, s32, s32, s32);
void updateTitleAnimCounter(void);
s32 updateTitleFade(s32);

#define TI_EX_MODE_FLG D_80196F20
#define CELL_SPY_SEL 25
#define TitlePrim (Ti.Prim)
#define pTitlePrim(cell, buf) (ti->Prim[(cell)].Sp[(buf)])

/**
 * Title-screen extra-mode menu task. It opens the menu with a slide-in animation, lets the player pick
 * an extra mode row and option with the d-pad, and on confirm either fades into the chosen mode or
 * closes the menu again; on cancel it also closes. When a mode is started it sets the title return
 * code and the new-game system flag.
 */
void titleExtraModeTask(void)
{
    register LONG i;
    register LONG j;
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn3)
    {
    case TI_EX_MODE_INIT:
        ti->Moji_kido = 0x80;
        ti->Ex_rtn = 0;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Cur = TI_SUB_ROW_START;
        ti->Ex_cur = 0;
        D_80196F20 = 0;
        ti->Sub_rtn3 = TI_EX_MODE_OPEN;
        if (Open_level >= 2)
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    pTitlePrim(CELL_EX_MODE + i, j).x0 = 96;
                    pTitlePrim(CELL_EX_MODE + 2 + i, j).x0 = 144;
                    pTitlePrim(CELL_EX_MODE + 4 + i, j).x0 = 192;
                }
            }
        }
        else
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    pTitlePrim(CELL_EX_MODE + i, j).x0 = 120;
                    pTitlePrim(CELL_EX_MODE + 2 + i, j).x0 = 168;
                    pTitlePrim(CELL_EX_MODE + 4 + i, j).x0 = 320;
                }
            }
        }
        /* fall through */
    case TI_EX_MODE_OPEN:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn3++;
        }
        break;
    case TI_EX_MODE_INPUT:
        if ((ti->Cur == TI_SUB_ROW_START) && SysFlag(SYS_PAD_REPEAT))
        {
            if (KeyPressPad1(PAD_LEFT) && (ti->Ex_cur != 0))
            {
                SoundEffect(4, 4, 0, 0);
                ti->Ex_cur--;
            }
            if (KeyPressPad1(PAD_RIGHT) && (ti->Ex_cur < Open_level))
            {
                SoundEffect(4, 4, 0, 0);
                ti->Ex_cur++;
            }
        }
        if (KeyTrgPad1(PAD_UP) && (ti->Cur != TI_SUB_ROW_START))
        {
            SoundEffect(4, 4, 0, 0);
            ti->Cur--;
        }
        if (KeyTrgPad1(PAD_DOWN) && (ti->Cur == TI_SUB_ROW_START))
        {
            SoundEffect(4, 4, 0, 0);
            ti->Cur++;
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
            if (ti->Cur == TI_SUB_ROW_START)
            {
                ti->Sub_rtn3 = TI_EX_MODE_FADE;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
            }
            else
            {
                SoundEffect(4, 5, 0, 0);
                ti->Sub_rtn3 = TI_EX_MODE_CLOSE;
            }
        }
        else
        {
            if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(4, 5, 0, 0);
                ti->Sub_rtn3 = TI_EX_MODE_CLOSE;
            }
            Title_disp_flicker();
        }
        break;
    case TI_EX_MODE_CLOSE:
        D_80196F20 = 1;
        ti->Disp_add = 2;
        ti->Disp_cnt = 0;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (--ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = TI_EX_ROW_GAME;
            ti->Sub_rtn2 = TI_EX_SEL_INPUT;
            ti->Sub_rtn3 = TI_EX_MODE_INIT;
        }
        break;
    case TI_EX_MODE_FADE:
        if (Title_fade_wait(0) == 0)
        {
            break;
        }
        ti->Sub_rtn3++;
        break;
    case TI_EX_MODE_START:
        ti->Main_rtn = 2;
        ti->Sub_rtn0 = TI_MAIN_GAME;
        System_flg[0] |= SYS_NEW_GAME;
        break;
    }
    Title_mode_disp((LONG)ti->Cur, (LONG)ti->Ex_cur);
    Title_moji_disp(TI_EX_ROW_GAME, 3, 24, D_80196F20);
}
