/* identical to GameMainLoop in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);

typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;

typedef struct TILE { ULONG data[4]; } TILE;
typedef struct DR_MODE { ULONG tag; ULONG code[2]; } DR_MODE;
typedef struct RECT { SHORT x, y, w, h; } RECT;
typedef struct DISPENV { UCHAR pad[0x14]; } DISPENV;
typedef struct DRAWENV { UCHAR pad[0x5C]; } DRAWENV;

typedef struct FADE
{
    SHORT Kido;
    SHORT Add;
    UCHAR Hrate;
    UCHAR Mask_r, Mask_g, Mask_b, Pri;
    UCHAR pad0[3];
    TILE T[2];
    DR_MODE Dr_mode[2];
    RECT Rect;
} FADE;

typedef struct DBUF
{
    DRAWENV Draw;
    DISPENV Disp;
    DR_MODE Curtain_Dm;
    DR_MODE Pause_Dm;
    TILE Bg_clr;
} DBUF;

typedef struct MAIN
{
    DBUF Db[2];
    DBUF* pDb;
    ULONG Pad_rmask;
    UCHAR Pad_wait_time, Pad_repeat_time, Vloop, Bg_chg_flg;
    FADE Fade[4];
    RECT Rect;
    UCHAR Bg_mode, Curtain_kido, Key_idx, Scrl_type;
    UCHAR Padoff_stop_flg[4][2];
    UCHAR Pollhost_flg;
} MAIN;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    ULONG* pOt0;
    ULONG Ot1[2][1024];
    ULONG* pOt1;
    ULONG Ot2[2][16];
    ULONG* pOt2;
    UCHAR Padd_data[2][36];
    ULONG Padd;
    ULONG Padd_trg;
    USHORT Padd1, Padd1_trg, Padd2, Padd2_trg;
    ULONG Key, Key_trg, Key_old, Random;
    UCHAR pad0[0x23F8 - 0x2134];
    UCHAR Cbuf_id;
    UCHAR pad1[0x398C - 0x23F9];
    ULONG System_flg;
    UCHAR pad2[0x39F0 - 0x3990];
    ULONG Status_flg;
    ULONG Stop_flg;
} GLOBAL;

typedef struct CD { UCHAR Cd_rtn_no; UCHAR Xa_rtn_no; } CD;
typedef struct GAME { UCHAR Doordemo_flg; } GAME;

extern MAIN dispEnvTable;
#define Main dispEnvTable
extern GLOBAL gGpuWork;
#define G gGpuWork
extern CD gCd;
#define Cd gCd
extern GAME gDoorDemoFlag;
#define Game gDoorDemoFlag
extern TILE gPauseOverlayTiles[2];
#define Pause gPauseOverlayTiles
extern UCHAR gPadActuatorLevel[];
#define Act_mtr_lv gPadActuatorLevel
extern UCHAR PauseText[];
extern RECT D_800109E8;

#define PAD_BUF_STAT 0
#define PAD_BUF_BTN_HI 2
#define PAD_BUF_BTN_LO 3
#define PAD_BUF_NO_PAD 0xFF
#define PAD_BUF_RELEASED 0xFF
#define PAD_R3 0x0400
#define PAD_START 0x0800
#define pKeyPad1(ofs) (pG->Padd_data[0][(ofs)])
#define pKeyPad2(ofs) (pG->Padd_data[1][(ofs)])
#define pKeyRelease() (pKeyPad1(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED, pKeyPad1(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED, pKeyPad2(PAD_BUF_BTN_LO) = PAD_BUF_RELEASED, pKeyPad2(PAD_BUF_BTN_HI) = PAD_BUF_RELEASED)
#define pKeyTrgPad(mask) (pG->Padd_trg & (mask))
#define PauseCnt (Main.Padoff_stop_flg[0][0])
#define pPauseCnt (pMain->Padoff_stop_flg[0][0])
#define GamePause (Main.Padoff_stop_flg[1][0])
#define KeyPauseHeld (*(USHORT*)Main.Padoff_stop_flg[2])
#define KeyPausePressed (*(USHORT*)Main.Padoff_stop_flg[3])
#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define StopFlag(mask) (G.Stop_flg & (mask))
#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define BgSetMode(mode, r, g, b) bgSetMode((mode), RGB(r, g, b))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), RGB(r, g, b), (rect))

#define SYS_WESTERN_VER (1UL << 6)
#define SYS_MOVIE (1UL << 9)
#define SYS_RESET (1UL << 12)
#define SYS_DEMO_MODE (1UL << 13)
#define SYS_FADE_OUT (1UL << 16)
#define SYS_ENDING (1UL << 21)
#define SYS_DOOR (1UL << 25)
#define SYS_IN_GAME (1UL << 30)
#define STAT_CINESCO (1UL << 4)
#define STAT_CAM_CHANGE (1UL << 20)
#define STAT_INSPECT (1UL << 21)
#define STOP_PAD (1UL << 24)
#define DOORDEMO_IDLE 0
#define BG_CHG_NONE 0
#define BG_MODE_CLEAR 2
#define FADE_BLEND_SUB 2
#define FADE_MASK_RED 4
#define FADE_MASK_GREEN 2
#define FADE_MASK_BLUE 1
#define FADE_MASK_RGB (FADE_MASK_RED | FADE_MASK_GREEN | FADE_MASK_BLUE)
#define MOJI_PROPORTIONAL (1 << 14)
#define PRINT_GREY 0
#define TASK_MAIN 0
#define TASK_SUB 1
#define TASK_AUX 2
#define TASK_TITLE 0
#define OT0_LEN 8
#define OT1_LEN 1024
#define OT2_LEN 16
#define OT_PAUSE 1
#define OT0_BACK (OT0_LEN - 1)
#define SCREEN_X 320
#define SCREEN_Y 240
#define CD_RTN_DONE 0
#define XA_RTN_STOP 0
#define BGM_PAUSE_ON 0
#define BGM_PAUSE_OFF 1
#define MESS_POS(x, y) ((x) | ((y) << 16))

extern VOID mainLoopInitNoop(VOID);
extern VOID initSystem(VOID);
#define Init_system initSystem
extern VOID clearOTagR(ULONG* ot, ULONG n);
#define ClearOTagR clearOTagR
extern VOID addPrimitive(ULONG* ot, VOID* prim);
#define AddPrim addPrimitive
extern LONG drawMojiText(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr);
#define Print14 drawMojiText
extern VOID setBgmPause(INT Resume);
#define Snd_bgm_pause setBgmPause
#define VSync vblankTimer
extern VOID drawSync(ULONG mode);
#define SetDispMask drawSync
extern VOID resetCallback(VOID);
#define ResetCallback resetCallback
extern VOID clearImageRect(RECT* rect, ULONG r, ULONG g, ULONG b);
#define ClearImage clearImageRect
extern VOID bgSetMode(ULONG mode, ULONG rgb);
#define Bg_set_mode bgSetMode
extern VOID func_8003204C(ULONG task);
#define Task_kill func_8003204C
extern VOID stopAllSeqAndCloseVabs(VOID);
#define Snd_sys_init2 stopAllSeqAndCloseVabs
extern VOID ssEnd(VOID);
#define SsEnd ssEnd
extern VOID stopSpuDmaTransfer(VOID);
#define SsQuit stopSpuDmaTransfer
extern VOID initSoundSystem(VOID);
#define Snd_sys_init initSoundSystem
extern VOID initGlobal(VOID);
#define Init_global initGlobal
extern VOID setMojiDrawBuffer(VOID);
#define Moji_mode_init setMojiDrawBuffer
extern VOID resetPrimBufferSlot(VOID);
#define Trans_pointer_set resetPrimBufferSlot
extern VOID loadCdTask(ULONG task, ULONG no);
#define Task_lexecute loadCdTask
extern VOID taskScheduler(VOID);
#define Scheduler taskScheduler
extern ULONG fadeGetStatus(ULONG no);
#define Fade_status fadeGetStatus
extern VOID fadeAdjust(ULONG no, ULONG kido, ULONG rgb, RECT* rect);
#define Fade_adjust fadeAdjust
extern VOID putDispEnv(DISPENV* disp);
#define PutDispEnv putDispEnv
extern VOID setDrawMode(DR_MODE* p, ULONG a, ULONG b, ULONG tpage, VOID* p2);
#define SetDrawMode setDrawMode
extern VOID debugDrawOTag(ULONG* ot);
#define DrawOTag debugDrawOTag
extern VOID updateMojiDisplay(VOID);
#define Moji_trans_main updateMojiDisplay
extern VOID updateFadePrimitives(VOID);
#define System_trans updateFadePrimitives
extern VOID swapRenderBuffers(VOID);
#define Swap_Cbuff swapRenderBuffers
extern VOID cdSystemControl(VOID);
#define Cd_system_control cdSystemControl
extern VOID updatePadInput(VOID);
#define Pad_set updatePadInput
extern LONG mojiSetMessage(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);
#define Mess_set mojiSetMessage

/**
 * Runs the main game loop: initializes the system, then each frame handles pause/reset/input, runs
 * scheduled tasks, applies fade-out, and submits rendering and CD/pad updates.
 */
VOID gameMainLoop(VOID)
{
    register MAIN* pMain; // alias of Main
    register GLOBAL* pG;  // alias of G
    RECT rect_unused;     // not used; reserves a stack slot
    ULONG Fade_busy;      // Fade_status result: non-zero once fade 0 has finished

    mainLoopInitNoop();
    Init_system();

    pMain = &Main;
    pG = &G;

    for (;;)
    {
    frame_start:
        if (pMain->Pollhost_flg != 0)
        {
            trap(0x400);
        }

        pG->pOt0 = pG->Ot0[pG->Cbuf_id];
        pG->pOt1 = pG->Ot1[pG->Cbuf_id];
        pG->pOt2 = pG->Ot2[pG->Cbuf_id];

        pMain->pDb = pMain->Db + pG->Cbuf_id;

        ClearOTagR(pG->pOt0, OT0_LEN);
        ClearOTagR(pG->pOt1, OT1_LEN);
        ClearOTagR(pG->pOt2, OT2_LEN);

        if (pKeyPad1(PAD_BUF_STAT) == PAD_BUF_NO_PAD)
        {
            pKeyRelease();
        }

        if (SysFlag(SYS_RESET))
        {
            goto frame_reset;
        }

        do
        {
            // pause: entered in game when pad 1 reports 0xFF; outside the Japanese build also after Start (below)
            if (SysFlag(SYS_IN_GAME) &&
                Main.Bg_chg_flg == BG_CHG_NONE &&
                Game.Doordemo_flg == DOORDEMO_IDLE &&
                *(USHORT*)&Cd.Cd_rtn_no == (CD_RTN_DONE | (XA_RTN_STOP << 8)) &&    // Cd_rtn_no and Xa_rtn_no in one read
                !StopFlag(STOP_PAD) &&
                !SysFlag(SYS_DOOR | SYS_ENDING | SYS_DEMO_MODE | SYS_MOVIE) &&
                !StatFlag(STAT_CINESCO | STAT_CAM_CHANGE) &&
                (GamePause != FALSE || pKeyPad1(PAD_BUF_STAT) == PAD_BUF_NO_PAD))
            {
                if (pPauseCnt < 2)
                {
                    if (pPauseCnt == 0)
                    {
                        AddPrim(pG->pOt0 + OT_PAUSE, Pause + pG->Cbuf_id);
                        AddPrim(pG->pOt0 + OT_PAUSE, &pMain->Db[pG->Cbuf_id].Pause_Dm);
                        Print14(135, 107, PRINT_GREY, MOJI_PROPORTIONAL, PauseText);
                    }

                    pPauseCnt++;

                    if (GamePause != FALSE)
                    {
                        Snd_bgm_pause(BGM_PAUSE_ON);
                        goto frame_update;
                    }
                }
                else
                {
                    KeyPausePressed = KeyPauseHeld;
                    KeyPauseHeld = ~((pKeyPad1(PAD_BUF_BTN_HI) << 8) | pKeyPad1(PAD_BUF_BTN_LO));

                    if ((KeyPauseHeld & PAD_R3) != 0)
                    {
                        KeyPauseHeld |= PAD_START;
                    }

                    KeyPausePressed = KeyPauseHeld & (KeyPausePressed ^ KeyPauseHeld);

                    if ((KeyPausePressed & PAD_START) != 0)
                    {
                        Snd_bgm_pause(BGM_PAUSE_OFF);
                        GamePause = FALSE;
                    }

                    Act_mtr_lv[1] = 0;
                    Act_mtr_lv[0] = 0;
                    VSync(0);
                    goto frame_start;

                frame_reset:
                    {
                        // soft reset, reached only from the SYS_RESET test above
                        RECT rect;    // VRAM area handed to ClearImage
                        rect = D_800109E8;

                        pG->Padd1 = 0;

                        SetDispMask(0);
                        VSync(0);
                        ResetCallback();

                        Cd.Cd_rtn_no = CD_RTN_DONE;
                        Cd.Xa_rtn_no = XA_RTN_STOP;

                        ClearImage((RECT*)&rect, 0, 0, 0);
                        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);

                        Task_kill(TASK_MAIN);
                        Task_kill(TASK_SUB);
                        Task_kill(TASK_AUX);

                        Snd_sys_init2();
                        SsEnd();
                        SsQuit();
                        Snd_sys_init();

                        Init_global();

                        Main.Curtain_kido = 0;
                        ClearOTagR(pG->pOt0, OT0_LEN);
                        ClearOTagR(pG->pOt1, OT1_LEN);
                        ClearOTagR(pG->pOt2, OT2_LEN);

                        Moji_mode_init();
                        Trans_pointer_set();

                        Task_lexecute(TASK_MAIN, TASK_TITLE);

                        goto frame_start;
                    }
                }
            }
            else
            {
                pPauseCnt = 0;
                if (GamePause != FALSE)
                {
                    break;
                }
            }

            Pad_set();
            if (!pKeyTrgPad(PAD_START))
            {
                break;
            }
            GamePause = TRUE;
            KeyPauseHeld = (USHORT)pG->Padd;
        } while (1);

        GamePause = FALSE;

    frame_update:
        Trans_pointer_set();
        Moji_mode_init();

        Scheduler();
        pG->Status_flg &= ~(STAT_INSPECT | STAT_CAM_CHANGE);

        if (SysFlag(SYS_FADE_OUT))
        {
            Fade_busy = Fade_status(0);
            if (Fade_busy != 0)
            {
                SetDispMask(0);
                PutDispEnv((DISPENV*)&(pMain->pDb)->Disp);
                SetDrawMode((DR_MODE*)&pMain->Fade[0].Dr_mode[pG->Cbuf_id], 1, 0, FADE_BLEND_SUB << 5, NULL);
                FadeAdjust(0, 0x1F, 8, 8, 8, NULL);
            }
            AddPrim(pG->pOt0, (VOID*)&pMain->Fade[0].T[pG->Cbuf_id]);
            AddPrim(pG->pOt0, (VOID*)&pMain->Fade[0].Dr_mode[pG->Cbuf_id]);
            pMain->Fade[0].Kido--;
            if ((INT)((UINT)(USHORT)pMain->Fade[0].Kido << 0x10) < 0)
            {
                G.System_flg &= ~SYS_FADE_OUT;
            }
            SetDispMask(0);
            VSync(0);
            DrawOTag(pG->pOt0 + OT0_BACK);
        }
        else
        {
            Moji_trans_main();
            System_trans();
            Swap_Cbuff();
            Cd_system_control();
        }
    }
}
