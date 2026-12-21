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
    UCHAR pad3[0x398C - 0x23FA];
    ULONG System_flg;
} GLOBAL_MIN;

extern GLOBAL_MIN gGame;
extern ULONG gSystemFlg;
extern TITLE_WORK gTitleMainRoutine;
extern ULONG gPadTrigger;
extern USHORT gPadHeld;
extern USHORT gKeyPressed;
extern ULONG gKeyTrigger;

#define G gGame
#define Ti gTitleMainRoutine
#define GpOt0 gPadTrigger
#define Padd1 gPadHeld
#define Padd1_trg gKeyPressed
#define Key_trg gKeyTrigger

#define KeyPressPad1(mask) (Padd1 & (mask))
#define KeyTrgPad1(mask) (Padd1_trg & (mask))
#define KeyPress(mask) (Key_trg & (mask))
#define KeyTrgPad(mask) (GpOt0 & (mask))
#define System_flg gSystemFlg
#define SysFlag(mask) (gSystemFlg & (mask))

#define TI_RTN_INIT 1
#define TI_RTN_MAIN 2
#define TI_MAIN_GAME 3
#define TI_SUB_ROW_START 0
#define TI_SUB_ROW_BACK 1
#define TITLE_CORE_BANK 17
#define CORE_VB_STREAM 0
#define SYS_TOFU_SURVIVOR (1UL << 0)
#define SYS_4TH_SURVIVOR (1UL << 3)
#define SYS_NEW_GAME (1UL << 17)
#define PAD_UP 0x1000
#define PAD_DOWN 0x4000
#define PAD_START 0x0800
#define KEY_CONFIRM 0x1000
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_TITLE_DECIDE 0x00
#define SOUND_CORE_CANCEL 0x05
#define SOUND_CORE_CURSOR 0x04
#define FADE_BLEND_ADD 1
#define FADE_BLEND_SUB 2
#define FADE_MASK_RGB 7
#define FADE_ATTR(slot, blend) (((blend) << 8) | (slot))
#define FadeSet(slot, blend, add, mask, pri) setFadeMode(FADE_ATTR((slot), (blend)), (add), (mask), (pri))
#define RGB(r, g, b) (((r) << 16) | ((g) << 8) | (b))
#define FadeAdjust(slot, level, r, g, b, rect) setFadeEntry((slot), (level), RGB((r), (g), (b)), (rect))
#define SoundEffect(a, b, c, d) stageSoundEffect(((a) * 0x1000000UL) + ((b) * 0x10000UL) + ((c) * 0x100UL), 0)
#define Pad_vib_set0(a, b) padVibSet0((a), (b))
#define Pad_vib_set1(a, b, c) padVibSet1((a), (b), (c))
#define Pad_vib_fade_set(a, b, c, d) padVibFadeSet((a), (b), (c), (d))
#define Title_logo_disp(a, b, c) drawTitleLogoPrim((a), (b), (c))
#define Moji_spy_disp() drawTitleSelectSprites()
#define Title_disp_flicker() updateTitleMenuBlink()
#define Title_bg_reload() copyTitleDataToWork()
#define Task_sleep(x) TaskSleep((x))
#define Fade_status(slot) isFadeDone((slot))

void setFadeMode(s32, s32, s32, s32);
s32 setFadeEntry(s32, s32, s32, s32);
s32 isFadeDone(s32);
void TaskSleep(s32);
void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void loadCoreSoundVab(s32, s32);
void stageSoundEffect(s32, s32);
void drawTitleLogoPrim(ULONG, ULONG, LONG);
void drawTitleSelectSprites(void);
void updateTitleMenuBlink(void);
void copyTitleDataToWork(void);

/**
 * Title-screen selection update (TITLE.C dieDemo). Advances the title logo fade, handles Start/confirm
 * to enter the game or cancel back to init (with rumble and sound effects), moves the two-row cursor
 * on Up/Down, and animates the logo and text fades.
 */
VOID dieDemo(VOID)
{
    TITLE_WORK* ti = &Ti;

    ti->Kido += ti->Add;
    FadeAdjust(3, ti->Kido, 0, 0, 0, NULL);
    if (Fade_status(3) != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
    {
        if (Fade_status(3) != 0)
        {
            if (ti->Cur == TI_SUB_ROW_START)
            {
                ti->Main_rtn = TI_RTN_MAIN;
                ti->Sub_rtn0 = TI_MAIN_GAME;
                System_flg |= SYS_NEW_GAME;
                if (SysFlag(SYS_TOFU_SURVIVOR))
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 255, 0);
                    Pad_vib_fade_set(4, 255, 60, 10);
                    Pad_vib_set1(20, 120, 30);
                    Pad_vib_fade_set(16, 120, 50, 50);
                }
                else
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 255, 0);
                    Pad_vib_fade_set(4, 255, 60, 10);
                }
                SoundEffect(SE_BANK_CORE, SOUND_CORE_TITLE_DECIDE, SE_2D, NULL);
                FadeSet(0, FADE_BLEND_ADD, -2048, FADE_MASK_RGB, 1);
                while (Fade_status(0) == 0)
                {
                    Title_logo_disp(0x80, 0x80, 0);
                    Moji_spy_disp();
                    Task_sleep(1);
                }
                FadeSet(0, FADE_BLEND_SUB, 128, FADE_MASK_RGB, 1);
            }
            else
            {
                ti->Main_rtn = TI_RTN_INIT;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                System_flg &= ~SYS_4TH_SURVIVOR;
                System_flg &= ~SYS_TOFU_SURVIVOR;
                FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
            }
            FadeAdjust(0, 0x200, 16, 16, 16, NULL);
            while (Fade_status(0) == 0)
            {
                Title_logo_disp(0x80, 0x80, 0);
                Moji_spy_disp();
                Task_sleep(1);
            }
            FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
            Task_sleep(1);
            if (ti->Cur != TI_SUB_ROW_START)
            {
                loadCoreSoundVab(TITLE_CORE_BANK, CORE_VB_STREAM);
            }
            Title_bg_reload();
            return;
        }
        ti->Add = -4096;
    }
    Title_disp_flicker();
    if (KeyTrgPad1(PAD_UP) && (ti->Cur == TI_SUB_ROW_BACK))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        ti->Cur = TI_SUB_ROW_START;
    }
    if (KeyTrgPad1(PAD_DOWN) && (ti->Cur == TI_SUB_ROW_START))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        ti->Cur = TI_SUB_ROW_BACK;
    }
    ti->Moji_kido += 16;
    if (ti->Moji_kido >= 0x80)
    {
        ti->Moji_kido = 0x80;
    }
    ti->Moji_kido2 += 16;
    if (ti->Moji_kido2 >= 0x80)
    {
        ti->Moji_kido2 = 0x80;
    }
    Title_logo_disp(ti->Moji_kido2, ti->Moji_kido, 1);
    Moji_spy_disp();
}
