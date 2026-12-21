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

extern TILE D_80196E84[2][4];
extern DR_MODE D_80196FA0[2][4];
extern UCHAR gCbufId[];
extern USHORT gPadHeld;
extern USHORT gKeyPressed;
extern ULONG gPadTrigger;
extern ULONG gKeyTrigger;
extern ULONG gSystemFlg[];
extern UCHAR gTitleMainRoutine;

#define Frame D_80196E84
#define Frame_d D_80196FA0
#define GCbuf gCbufId[0]
#define GpOt1 (*(ULONG **)(gCbufId - 0x3B4))
#define System_flg gSystemFlg
#define Padd_trg gPadTrigger
#define Padd1 gPadHeld
#define Padd1_trg gKeyPressed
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

void setCdAsyncSlotFlag(s32 arg0);
void setFadeMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setFadeEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 isFadeDone(s32 arg0);
void TaskSleep(s32 arg0);
void initSprtFlatPrim(void *arg0);
void setPrimSemiTrans(void *arg0, s32 arg1);
u32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimToList(ULONG *arg0, void *arg1);
void stageSoundEffect(s32 arg0, s32 arg1);
void bgSetMode(s32 arg0, s32 arg1);
void initMovieWork(s32 arg0);
void clearCdAsyncSlotFlag(s32 arg0);
void releaseCdAsyncSlot(void);

#define FadeSet(slot, blend, add, mask, pri) setFadeMode(((blend) << 8) | (slot), (add), (mask), (pri))
#define FadeAdjust(slot, level, r, g, b, rect) setFadeEntry((slot), (level), ((r) << 16) | ((g) << 8) | (b), 0)
#define Fade_status(slot) isFadeDone((slot))
#define Task_suspend(level) setCdAsyncSlotFlag((level))
#define Task_sleep(n) TaskSleep((n))
#define Task_signal(level) clearCdAsyncSlotFlag((level))
#define Task_exit() releaseCdAsyncSlot()
#define SetTile(p) initSprtFlatPrim((p))
#define SetSemiTrans(p, s) setPrimSemiTrans((p), (s))
#define GetTPage(a, b, c, d) getTPage((a), (b), (c), (d))
#define SetDrawMode(p, a, b, c, d) initDrawModePrim((p), (a), (b), (c), 0)
#define AddPrim(ot, p) addPrimToList((ot), (void *)(p))
#define SoundEffect(bank, no, flg, ptr) stageSoundEffect(((bank) * 0x1000000UL) + ((no) * 0x10000UL) + ((flg) * 0x100UL), 0)
#define BgSetMode(mode, a, b, c) bgSetMode((mode), 0)
#define Init_movie_work(x) initMovieWork((x))
#define KeyPress(mask) (Key_trg & (mask))
#define KeyTrgPad(mask) (Padd_trg & (mask))
#define KeyTrgPad1(mask) (Padd1_trg & (mask))
#define SysFlag(mask) (System_flg[0] & (mask))
#define Ti_Main_rtn gTitleMainRoutine
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CURSOR 4
#define SOUND_CORE_CONFIRM 6
#define SOUND_CORE_CANCEL 5

/**
 * Runs the title info/menu task: fades in the selection UI, handles cursor/confirm/cancel input, and
 * launches the selected movie or 4th Survivor mode.
 */
static void titleInfoTask(void)
{
    ULONG fade_sts;
    LONG i;
    LONG j;
    LONG state;
    LONG choice;
    LONG move_cnt;
    LONG ofs_x;
    LONG side;

    Task_suspend(TASK_MAIN);
    FadeSet(0, FADE_BLEND_SUB, 1365, FADE_MASK_RGB, 0);
    FadeAdjust(0, 0, 0, 0, 0, 0);
    while (1)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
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
        FadeSet(0, FADE_BLEND_SUB, -1364, FADE_MASK_RGB, 0);
        FadeAdjust(0, 0, 0, 0, 0, 0);
        side = 0;
        ofs_x = 0;
        state = 0;
        choice = 0;
        while (1)
        {
            switch (state)
            {
            case 0:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    state = 1;
                }
                break;
            case 1:
                move_cnt = 8;
                if ((side == 0) && KeyTrgPad1(PAD_RIGHT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, 0);
                    state = 2;
                }
                if ((side == 1) && KeyTrgPad1(PAD_LEFT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, 0);
                    state = 3;
                }
                if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
                {
                    if (side == 0)
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, 0);
                        choice = 1;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, 0);
                        choice = 2;
                    }
                    state = 4;
                }
                if (KeyPress(KEY_CANCEL))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, 0);
                    Ti_Main_rtn = 1;
                    state = 4;
                }
                break;
            case 2:
                side = 1;
                ofs_x = 148 - (148 * move_cnt * move_cnt * move_cnt * move_cnt) / 4096;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 3:
                side = 0;
                ofs_x = (148 * move_cnt * move_cnt * move_cnt * move_cnt) / 4096;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 4:
                FadeSet(0, FADE_BLEND_SUB, 1365, FADE_MASK_RGB, 0);
                FadeAdjust(0, 0, 0, 0, 0, 0);
                state = 5;
            case 5:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
                    switch (choice)
                    {
                    case 1:
                        state = 6;
                        Init_movie_work(MOVIE_R200_3);
                        break;
                    case 2:
                        System_flg[0] |= SYS_4TH_SURVIVOR;
                    case 0:
                        Task_signal(TASK_MAIN);
                        Task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while (SysFlag(SYS_MOVIE))
                {
                    Task_sleep(1);
                }
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                FadeAdjust(0, 0x7FFF, 255, 255, 255, 0);
                goto Title_info_restart;
            }
            Frame[GCbuf][0].w = ofs_x + 20;
            Frame[GCbuf][1].x0 = ofs_x + 152;
            Frame[GCbuf][1].w = 168 - ofs_x;
            for (i = 0; i < 2; i++)
            {
                AddPrim(GpOt1 + 1, &Frame[GCbuf][i]);
                AddPrim(GpOt1 + 1, &Frame_d[GCbuf][i]);
            }
            Task_sleep(1);
        }
    }
}
