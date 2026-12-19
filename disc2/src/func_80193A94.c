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
extern UCHAR D_800CE598[];
extern USHORT D_800CE304;
extern USHORT D_800CE2BE;
extern ULONG D_800CE2B8;
extern ULONG D_800CE2C8;
extern ULONG D_800CFB2C[];
extern UCHAR D_80197018;

#define Frame D_80196E9C
#define Frame_d D_80196FB8
#define GCbuf D_800CE598[0]
#define GpOt1 (*(ULONG **)(D_800CE598 - 0x3B4))
#define System_flg D_800CFB2C
#define Padd_trg D_800CE2B8
#define Padd1 D_800CE304
#define Padd1_trg D_800CE2BE
#define Key_trg D_800CE2C8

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

void func_800320FC(s32 arg0);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002C350(s32 arg0);
void func_80031FB0(s32 arg0);
void func_8008FAEC(void *arg0);
void func_8008F984(void *arg0, s32 arg1);
u32 func_8008F7A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80091264(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8008F8D0(ULONG *arg0, void *arg1);
void func_8005BA00(s32 arg0, s32 arg1);
void func_8002BDA8(s32 arg0, s32 arg1);
void func_8003216C(s32 arg0);
void func_80032128(s32 arg0);
void func_80032000(void);

#define FadeSet(slot, blend, add, mask, pri) func_8002C1A0(((blend) << 8) | (slot), (add), (mask), (pri))
#define FadeAdjust(slot, level, r, g, b, rect) func_8002C2B0((slot), (level), ((r) << 16) | ((g) << 8) | (b), 0)
#define Fade_status(slot) func_8002C350((slot))
#define Task_suspend(level) func_800320FC((level))
#define Task_sleep(n) func_80031FB0((n))
#define Task_signal(level) func_80032128((level))
#define Task_exit() func_80032000()
#define SetTile(p) func_8008FAEC((p))
#define SetSemiTrans(p, s) func_8008F984((p), (s))
#define GetTPage(a, b, c, d) func_8008F7A4((a), (b), (c), (d))
#define SetDrawMode(p, a, b, c, d) func_80091264((p), (a), (b), (c), 0)
#define AddPrim(ot, p) func_8008F8D0((ot), (void *)(p))
#define SoundEffect(bank, no, flg, ptr) func_8005BA00(((bank) * 0x1000000UL) + ((no) * 0x10000UL) + ((flg) * 0x100UL), 0)
#define BgSetMode(mode, a, b, c) func_8002BDA8((mode), 0)
#define Init_movie_work(x) func_8003216C((x))
#define KeyPress(mask) (Key_trg & (mask))
#define KeyTrgPad(mask) (Padd_trg & (mask))
#define KeyTrgPad1(mask) (Padd1_trg & (mask))
#define SysFlag(mask) (System_flg[0] & (mask))
#define Ti_Main_rtn D_80197018
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CURSOR 4
#define SOUND_CORE_CONFIRM 6
#define SOUND_CORE_CANCEL 5

static void func_80193A94(void)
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
