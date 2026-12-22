/* identical to func_80193A7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    USHORT w, h;
} TILE;

typedef struct {
    UCHAR d[0xC];
} DR_MODE;

extern TILE D_80196E9C[2][4];
extern DR_MODE D_80196FB8[2][4];
extern UCHAR gDrawBufferId[];
extern USHORT pad1State;
extern USHORT pad1Trigger;
extern ULONG padTrigger;
extern ULONG gKeyTrigger;
extern ULONG gSysFlag[];
extern UCHAR titleWork;

#define Frame D_80196E9C
#define Frame_d D_80196FB8
#define GCbuf gDrawBufferId[0]
#define GpOt1 (*(ULONG **)(gDrawBufferId - 0x3B4))
#define System_flg gSysFlag
#define Padd_trg padTrigger
#define Padd1 pad1State
#define Padd1_trg pad1Trigger
#define Key_trg gKeyTrigger

#define PAD_START 0x0800
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define KEY_CONFIRM 0x1000
#define KEY_CANCEL 0x2000
#define SYS_4TH_SURVIVOR (1UL << 3)
#define SYS_MOVIE (1UL << 9)

#define FADE_BLEND_ADD 1
#define FADE_BLEND_SUB 2
#define FADE_MASK_RGB 7
#define TASK_MAIN 0
#define BG_MODE_ROOM 0
#define BG_MODE_CLEAR 2
#define MOVIE_R200_3 5

void taskSuspend(s32 arg0);
void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fadeGetStatus(s32 arg0);
void taskSleep(s32 arg0);
void setTile(void *arg0);
void setSemiTrans(void *arg0, s32 arg1);
u32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimitive(ULONG *arg0, void *arg1);
void soundEffect(s32 arg0, s32 arg1);
void bgSetMode(s32 arg0, s32 arg1);
void initMovieWork(s32 arg0);
void taskSignal(s32 arg0);
void taskExit(void);

#define FadeSet(slot, blend, add, mask, pri) fadeSet(((blend) << 8) | (slot), (add), (mask), (pri))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), ((r) << 16) | ((g) << 8) | (b), 0)
#define Fade_status(slot) fadeGetStatus((slot))
#define Task_suspend(level) taskSuspend((level))
#define Task_sleep(n) taskSleep((n))
#define Task_signal(level) taskSignal((level))
#define Task_exit() taskExit()
#define SetTile(p) setTile((p))
#define SetSemiTrans(p, s) setSemiTrans((p), (s))
#define GetTPage(a, b, c, d) getTPage((a), (b), (c), (d))
#define SetDrawMode(p, a, b, c, d) setDrawMode((p), (a), (b), (c), 0)
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))
#define SoundEffect(bank, no, flg, ptr) soundEffect(((bank) * 0x1000000UL) + ((no) * 0x10000UL) + ((flg) * 0x100UL), 0)
#define BgSetMode(mode, a, b, c) bgSetMode((mode), 0)
#define Init_movie_work(x) initMovieWork((x))
#define KeyPress(mask) (Key_trg & (mask))
#define KeyTrgPad(mask) (Padd_trg & (mask))
#define KeyTrgPad1(mask) (Padd1_trg & (mask))
#define SysFlag(mask) (System_flg[0] & (mask))
#define Ti_Main_rtn titleWork
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CURSOR 4
#define SOUND_CORE_CONFIRM 6
#define SOUND_CORE_CANCEL 5

/* States of the info-menu state machine. */
enum
{
    TITLE_INFO_FADE_IN = 0,
    TITLE_INFO_INPUT,
    TITLE_INFO_SLIDE_RIGHT,
    TITLE_INFO_SLIDE_LEFT,
    TITLE_INFO_CONFIRM,
    TITLE_INFO_FADE_OUT,
    TITLE_INFO_WAIT_MOVIE
};

/* What the player picked in the info menu. */
enum
{
    TITLE_CHOICE_NONE = 0,
    TITLE_CHOICE_MOVIE,
    TITLE_CHOICE_4TH_SURVIVOR
};

#define TITLE_FADE_SLOT 0
#define TITLE_FADE_LEVEL 1365
#define TITLE_FADE_LEVEL_BACK (-1364)
#define TITLE_SLIDE_DISTANCE 148
#define TITLE_SLIDE_STEPS 8
#define TITLE_SLIDE_SCALE 4096
#define TITLE_FRAME_LEFT_X 20
#define TITLE_FRAME_RIGHT_X 152
#define TITLE_FRAME_RIGHT_W 168

/**
 * Title-screen info menu task. Fades the screen in, animates the selection
 * frame between the two menu entries and handles their input. Confirming
 * either starts the R200_3 movie or unlocks 4th Survivor and hands control
 * back to the main title task; cancelling tells the title task to leave.
 */
static void titleInfoTask(void)
{
    ULONG fadeStatus;
    LONG i;
    LONG j;
    LONG state;
    LONG choice;
    LONG slideStep;
    LONG slideOffset;
    LONG selectedSide;

    Task_suspend(TASK_MAIN);
    FadeSet(TITLE_FADE_SLOT, FADE_BLEND_SUB, TITLE_FADE_LEVEL, FADE_MASK_RGB, 0);
    FadeAdjust(TITLE_FADE_SLOT, 0, 0, 0, 0, 0);
    while (1)
    {
        fadeStatus = Fade_status(TITLE_FADE_SLOT);
        if (fadeStatus != 0)
        {
            break;
        }
        Task_sleep(1);
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            USHORT tpage;
            SetTile(&Frame[i][j]);
            SetSemiTrans(&Frame[i][j], 1);
            tpage = GetTPage(1, 2, 512, 0);
            SetDrawMode(&Frame_d[i][j], 0, 0, (ULONG)tpage, 0);
        }
    }
Title_info_restart:
    {
        FadeSet(TITLE_FADE_SLOT, FADE_BLEND_SUB, TITLE_FADE_LEVEL_BACK, FADE_MASK_RGB, 0);
        FadeAdjust(TITLE_FADE_SLOT, 0, 0, 0, 0, 0);
        selectedSide = 0;
        slideOffset = 0;
        state = TITLE_INFO_FADE_IN;
        choice = TITLE_CHOICE_NONE;
        while (1)
        {
            switch (state)
            {
            case TITLE_INFO_FADE_IN:
                fadeStatus = Fade_status(TITLE_FADE_SLOT);
                if (fadeStatus != 0)
                {
                    state = TITLE_INFO_INPUT;
                }
                break;
            case TITLE_INFO_INPUT:
                slideStep = TITLE_SLIDE_STEPS;
                if ((selectedSide == 0) && KeyTrgPad1(PAD_RIGHT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, 0);
                    state = TITLE_INFO_SLIDE_RIGHT;
                }
                if ((selectedSide == 1) && KeyTrgPad1(PAD_LEFT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, 0);
                    state = TITLE_INFO_SLIDE_LEFT;
                }
                if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
                {
                    if (selectedSide == 0)
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, 0);
                        choice = TITLE_CHOICE_MOVIE;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, 0);
                        choice = TITLE_CHOICE_4TH_SURVIVOR;
                    }
                    state = TITLE_INFO_CONFIRM;
                }
                if (KeyPress(KEY_CANCEL))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, 0);
                    Ti_Main_rtn = 1;
                    state = TITLE_INFO_CONFIRM;
                }
                break;
            case TITLE_INFO_SLIDE_RIGHT:
                selectedSide = 1;
                slideOffset = TITLE_SLIDE_DISTANCE - (TITLE_SLIDE_DISTANCE * slideStep * slideStep * slideStep * slideStep) / TITLE_SLIDE_SCALE;
                slideStep--;
                if (slideStep < 0)
                {
                    state = TITLE_INFO_FADE_IN;
                }
                break;
            case TITLE_INFO_SLIDE_LEFT:
                selectedSide = 0;
                slideOffset = (TITLE_SLIDE_DISTANCE * slideStep * slideStep * slideStep * slideStep) / TITLE_SLIDE_SCALE;
                slideStep--;
                if (slideStep < 0)
                {
                    state = TITLE_INFO_FADE_IN;
                }
                break;
            case TITLE_INFO_CONFIRM:
                FadeSet(TITLE_FADE_SLOT, FADE_BLEND_SUB, TITLE_FADE_LEVEL, FADE_MASK_RGB, 0);
                FadeAdjust(TITLE_FADE_SLOT, 0, 0, 0, 0, 0);
                state = TITLE_INFO_FADE_OUT;
                /* fall through */
            case TITLE_INFO_FADE_OUT:
                fadeStatus = Fade_status(TITLE_FADE_SLOT);
                if (fadeStatus != 0)
                {
                    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
                    switch (choice)
                    {
                    case TITLE_CHOICE_MOVIE:
                        state = TITLE_INFO_WAIT_MOVIE;
                        Init_movie_work(MOVIE_R200_3);
                        break;
                    case TITLE_CHOICE_4TH_SURVIVOR:
                        System_flg[0] |= SYS_4TH_SURVIVOR;
                        /* fall through */
                    case TITLE_CHOICE_NONE:
                        Task_signal(TASK_MAIN);
                        Task_exit();
                        break;
                    }
                }
                break;
            case TITLE_INFO_WAIT_MOVIE:
                while (SysFlag(SYS_MOVIE))
                {
                    Task_sleep(1);
                }
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                FadeAdjust(TITLE_FADE_SLOT, 0x7FFF, 255, 255, 255, 0);
                goto Title_info_restart;
            }
            Frame[GCbuf][0].w = slideOffset + TITLE_FRAME_LEFT_X;
            Frame[GCbuf][1].x0 = slideOffset + TITLE_FRAME_RIGHT_X;
            Frame[GCbuf][1].w = TITLE_FRAME_RIGHT_W - slideOffset;
            for (i = 0; i < 2; i++)
            {
                AddPrim(GpOt1 + 1, &Frame[GCbuf][i]);
                AddPrim(GpOt1 + 1, &Frame_d[GCbuf][i]);
            }
            Task_sleep(1);
        }
    }
}
