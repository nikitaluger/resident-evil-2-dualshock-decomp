/* identical to gameTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */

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

typedef struct VECTOR { LONG vx, vy, vz, pad; } VECTOR;
typedef struct SVECTOR { SHORT vx, vy, vz, pad; } SVECTOR;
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

typedef struct AT_DATA { LONG X; LONG Y; LONG Z; UCHAR pad[0x20 - 12]; } AT_DATA;
typedef struct ITEM_WORK { UCHAR Id, Num, Size, dummy; } ITEM_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0x20E];
    UCHAR Key_idx;
    UCHAR pad1[0x220 - 0x20F];
    USHORT Save_cnt;
    UCHAR pad2[0x378 - 0x222];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT Cut_no;
    UCHAR pad3[0x38E - 0x37E];
    SHORT Count_down_timer;
    UCHAR pad4[0x3B0 - 0x390];
    ULONG Common_flg[8];
    UCHAR pad5[0x418 - 0x3D0];
    ULONG Item_flg[8];
    UCHAR pad6[0x588 - 0x438];
    ULONG Zapping_flg[2];
} SAVE_DATA;

typedef struct GAME
{
    UCHAR Doordemo_flg;
    UCHAR Plight_flg;
    UCHAR Plight_cnt;
    UCHAR Plight_col[3];
    UCHAR pad0;
    ULONG Plight_bak[10];
    VECTOR Plight_pos;
    ULONG Move_flg;
    ULONG Stop_bak_;
} GAME;
typedef struct PDEMO { USHORT Pdemo_cnt; } PDEMO;
typedef struct MOJI { UCHAR pad0[0x5C8C]; UCHAR Mess_flg; } MOJI;
typedef struct STATUS { UCHAR pad0[0x10]; UCHAR St_type; } STATUS;
typedef struct KAGE_WORK { UCHAR pad0[0x14]; VECTOR* pPos; } KAGE_WORK;

typedef VOID (*CODE_PTR)();
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR pad0[3];
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR pad1[0x38 - 0x0A];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    UCHAR pad2[0x76 - 0x50];
    SHORT Cdir_y;
    UCHAR pad3[0x84 - 0x78];
    AT_DATA Atd[4];
    UCHAR pad4[0x106 - 0x104];
    UCHAR nFloor;
    UCHAR pad5[0x10E - 0x107];
    USHORT Type;
    ULONG Sca_info;
    UCHAR pad6[0x15C - 0x114];
    SHORT Fpos_x;
    SHORT Fpos_y;
    SHORT Fpos_z;
    UCHAR pad7[0x16C - 0x162];
    ULONG* pKage_work;
    UCHAR pad8[0x198 - 0x170];
    void* pSin_parts_ptr;
    UCHAR pad9[0x1C2 - 0x19C];
    SHORT Ground;
    UCHAR pad10[0x1D3 - 0x1C4];
    UCHAR Damage_cnt;
    UCHAR pad11[0x1F0 - 0x1D4];
    ULONG L_pl;
    UCHAR pad12[0x204 - 0x1F4];
    CODE_PTR pTbefore_func;
    CODE_PTR pTafter_func;
} ENEMY_WORK;
typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR pad0[3];
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR pad1[0x38 - 0x0A];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    UCHAR pad2[0x76 - 0x50];
    SHORT Cdir_y;
    UCHAR pad3[0x84 - 0x78];
    AT_DATA Atd[4];
    UCHAR pad4[0x106 - 0x104];
    UCHAR nFloor;
    UCHAR pad5[0x10E - 0x107];
    USHORT Type;
    ULONG Sca_info;
    UCHAR pad6[0x15C - 0x114];
    SHORT Fpos_x;
    SHORT Fpos_y;
    SHORT Fpos_z;
    UCHAR pad7[0x16C - 0x162];
    ULONG* pKage_work;
    UCHAR pad8[0x198 - 0x170];
    void* pSin_parts_ptr;
    UCHAR pad9[0x1C2 - 0x19C];
    SHORT Ground;
    UCHAR pad10[0x1D3 - 0x1C4];
    UCHAR Damage_cnt;
    UCHAR pad11[0x1F0 - 0x1D4];
    ULONG L_pl;
    UCHAR pad12[0x204 - 0x1F4];
    CODE_PTR pTbefore_func;
    CODE_PTR pTafter_func;
    SHORT Spd_base_x;
    SHORT Spd_base_y;
    SHORT Spd_base_z;
    SHORT Kage_ofs;
    UCHAR pad13[0x21C - 0x214];
} PLAYER_WORK;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x211C - 0x40];
    USHORT Padd1;
    USHORT Padd1_trg;
    UCHAR pad1[0x2128 - 0x2120];
    ULONG Key_trg;
    UCHAR pad2[0x2148 - 0x212C];
    ENEMY_WORK* pEm;
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad3[0x398C - 0x2150];
    ULONG System_flg;
    UCHAR pad4[0x39F0 - 0x3990];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad5[0x3A0A - 0x39F8];
    UCHAR Next_cut_no;
    UCHAR pad6[0x3A0C - 0x3A0B];
    USHORT Room_enemy_flg;
    UCHAR pad7[0x3A10 - 0x3A0E];
    PLAYER_WORK Player;
    ENEMY_WORK* pEnemy[34];
    CODE_PTR Em_move_tbl[96];
    UCHAR pad8[0x804A - 0x3E34];
    USHORT Pdemo_cnt;
    UCHAR pad9[0x82B0 - 0x804C];
    CODE_PTR Front_func;
    CODE_PTR Back_func;
    UCHAR pad10[0x82BC - 0x82B8];
    SAVE_DATA SaveData;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern MAIN dispEnvTable;
#define Main dispEnvTable
extern GAME gDoorDemoFlag;
#define Game gDoorDemoFlag
extern PDEMO D_800DF37C;
#define Demo D_800DF37C
extern MOJI gCharDisp;
#define Moji gCharDisp
extern STATUS gStatusWork;
#define St gStatusWork
extern UCHAR gKeyIdxBackup;
#define Key_idx_last_2 gKeyIdxBackup
extern SCHAR gTimerColTable[9];
#define Timer_col_tbl gTimerColTable
extern INT gStopBak;
#define Stop_bak gStopBak
extern ULONG gStatusBak;
#define Status_bak gStatusBak
extern VECTOR gPlayerScaPos;
#define V gPlayerScaPos
extern VECTOR gKagePos;
#define Kpos gKagePos
extern SVECTOR gKageOfs;
#define Kofs gKageOfs
extern CODE_PTR D_80010804;
#define pEx_battle D_80010804
extern UCHAR D_800109A4[];
extern UCHAR D_800109B4[];

#define PauseCnt (Main.Padoff_stop_flg[0][0])
#define LogoSync (Main.Padoff_stop_flg[0][1])
#define SkipState (Main.Padoff_stop_flg[1][1])
#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define StopFlag(mask) (G.Stop_flg & (mask))
#define MessageFlag(mask) (Moji.Mess_flg & (mask))
#define KeyTrgPad1(mask) (G.Padd1_trg & (mask))
#define KeyPress(mask) (G.Key_trg & (mask))
#define BombFlag(Item_flg) (*(UCHAR*)&(Item_flg)[7])
#define Flg_ck(p, x) checkBitFlag((ULONG*)(p), (x))
#define Flg_on(p, x) setBitFlag((ULONG*)(p), (x))
#define SE_BANK_SFT 24
#define SE_NO_SFT 16
#define SE_BANK(bank) ((bank) << SE_BANK_SFT)
#define SE_NO(no) ((no) << SE_NO_SFT)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SoundEffect(bank, no, mode, pVec) soundEffect(SE_STAD(bank, no, mode), (VECTOR*)(pVec))
#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define FADE_ATTR(slot, blend) ((slot) | ((blend) << 8))
#define FadeSet(slot, blend, add, mask, pri) fadeSet(FADE_ATTR(slot, blend), (add), (mask), (pri))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), RGB(r, g, b), (rect))
#define BgSetMode(mode, r, g, b) bgSetMode((mode), RGB(r, g, b))
#define PRINT14_VA LONG (*)(ULONG, ULONG, ULONG, ULONG, UCHAR*, ...)
#define Print14 drawMojiText
#define Title_game_init initGameSession
#define Set_door runDoorTransition
#define Game_pad_wait_task gamePadWaitTask
#define Windows messageTaskLoop
#define Status runStatusScreen
#define Pl_set_packet buildPlayerModelPackets
#define SetSpadStack setStackToSpad
#define ResetSpadStack resetStackFromSpad
#define Set_front_pos computeEnemyOffsetPosition
#define Rot_vector rotateVectorByDir
#define Task_sleep taskSleep
#define Task_execute startTaskSlot
#define Task_lexecute loadCdTask
#define Task_lchain taskLoadChain
#define Task_status getTaskStatus
#define Gun_light_set setGunLight
#define Gun_light_reset gunLightReset
#define Joint_trans2 transformEntityParts
#define MulKage mulKage
#define Kage_work_sort drawShadowPrims
#define Kage_work9_sort sortKageWork9
#define Esp_move updateEspWorkSystem
#define Mirror_trans renderEntityInMirror
#define Mirror_matrix_set buildMirrorCameraMatrix
#define Cut_check vcutTriggerCheck
#define Init_global initGlobal
#define Fade_status fadeGetStatus
#define Fade_adjust fadeAdjust
#define Fade_set fadeSet
#define Bg_set_mode bgSetMode
#define Oba_ck_em2 collectEnemyBoxCollisions
#define Sca_ck_em checkActorFloorCollision
#define Om_move updateObjectModelInteractions
#define Om_trans drawRoomObjectModels
#define Pad_vib_init clearPadVibration
#define Player_move updatePlayerMain
#define Psp_trans buildCutSceneSprites
#define Sca_ck_hit checkScaCollision
#define Sca_get_ground scaCheckCollision
#define Sce_at refreshSceAotTriggers
#define Sce_scheduler sceneUpdateFrame
#define Scr_effect updateStatusTextScroll
#define Snd_key_off_all sndKeyOffAll
#define Snd_se_stad soundEffect
#define Prim_trans trackMaxPrimOffset
#define SquareRoot0 isqrt

extern VOID initGameSession(VOID);
extern VOID runDoorTransition(VOID);
extern VOID gamePadWaitTask(VOID);
extern VOID messageTaskLoop(VOID);
extern VOID runStatusScreen(VOID);
extern VOID buildPlayerModelPackets(VOID);
extern VOID setStackToSpad(VOID);
extern VOID resetStackFromSpad(VOID);
extern VOID computeEnemyOffsetPosition(ENEMY_WORK*);
extern VOID rotateVectorByDir(SHORT, SVECTOR*, SVECTOR*);
extern VOID setBitFlag(ULONG*, ULONG);
extern ULONG checkBitFlag(ULONG*, ULONG);
extern VOID taskSleep(ULONG);
extern VOID startTaskSlot(ULONG, CODE_PTR);
extern VOID loadCdTask(ULONG, ULONG);
extern VOID taskLoadChain(ULONG);
extern ULONG getTaskStatus(ULONG);
extern VOID setGunLight(VOID);
extern VOID gunLightReset(VOID);
extern VOID transformEntityParts(ENEMY_WORK*, void*, ULONG, VECTOR*);
extern VOID mulKage(KAGE_WORK*, SHORT, SHORT, ULONG);
extern VOID drawShadowPrims(VOID);
extern VOID sortKageWork9(VOID);
extern VOID updateEspWorkSystem(VOID);
extern VOID renderEntityInMirror(ENEMY_WORK*);
extern VOID buildMirrorCameraMatrix(VOID);
extern ULONG vcutTriggerCheck(ULONG);
extern VOID initGlobal(VOID);
extern ULONG fadeGetStatus(ULONG);
extern VOID fadeAdjust(ULONG, ULONG, ULONG, RECT*);
extern VOID fadeSet(USHORT, SHORT, ULONG, ULONG);
extern VOID bgSetMode(ULONG, ULONG);
extern VOID collectEnemyBoxCollisions(ENEMY_WORK*);
extern VOID checkActorFloorCollision(ENEMY_WORK*, ULONG);
extern VOID updateObjectModelInteractions(VOID);
extern VOID drawRoomObjectModels(VOID);
extern VOID clearPadVibration(VOID);
extern VOID updatePlayerMain(ENEMY_WORK*);
extern VOID buildCutSceneSprites(VOID);
extern ULONG checkScaCollision(VECTOR*, LONG, ULONG, ULONG);
extern LONG scaCheckCollision(VECTOR*, LONG, ULONG, ULONG);
extern VOID refreshSceAotTriggers(VOID);
extern VOID sceneUpdateFrame(VOID);
extern VOID updateStatusTextScroll(VOID);
extern VOID sndKeyOffAll(VOID);
extern VOID soundEffect(ULONG, VECTOR*);
extern VOID trackMaxPrimOffset(VOID);
extern ULONG isqrt(ULONG);
extern LONG drawMojiText(ULONG, ULONG, ULONG, ULONG, UCHAR*);
#define EM_BE_ENABLED (1UL << 0)
#define EM_TYPE_STOP_FLG (1 << 15)
#define KAGE_MASK (1UL << 10)
#define EM_BE_SHADOW_SHIFT 9
#define PL_SCA_FRONT_SHIFT 16
#define PLD_COUNT 0x10
#define PL_R0_INIT 0
#define SCA_PL (1 << 15)
#define SCA_GROUND(sc_id) ((ULONG)(sc_id) << 8)
#define SCA_GROUND_OM 0
#define TCB_FREE 0
#define SYS_TOFU_SURVIVOR (1UL << 0)
#define SYS_INTRO_PENDING (1UL << 1)
#define SYS_TIMER_EXPIRED (1UL << 2)
#define SYS_4TH_SURVIVOR (1UL << 3)
#define SYS_EASY_MODE (1UL << 5)
#define SYS_WESTERN_VER (1UL << 6)
#define SYS_NEW_GAME_DIED (1UL << 7)
#define SYS_MOVIE (1UL << 9)
#define SYS_MEM_CARD (1UL << 10)
#define SYS_DEMO_MODE (1UL << 13)
#define SYS_CURTAIN_OFF (1UL << 14)
#define SYS_FADE_OUT (1UL << 16)
#define SYS_NEW_GAME (1UL << 17)
#define SYS_SAVE_GAME (1UL << 18)
#define SYS_PSP_OFF (1UL << 20)
#define SYS_ENDING (1UL << 21)
#define SYS_EX_BATTLE (1UL << 24)
#define SYS_DOOR (1UL << 25)
#define SYS_GAME_OVER (1UL << 26)
#define SYS_CONFIG (1UL << 27)
#define SYS_IN_GAME (1UL << 30)
#define STAT_CINESCO (1UL << 4)
#define STAT_PL_BUSY (1UL << 6)
#define STAT_CAM_LOCK (1UL << 8)
#define STAT_STATUS_SCREEN (1UL << 15)
#define STAT_MIRROR_MATRIX (1UL << 16)
#define STAT_SKIP_UPDATE (1UL << 24)
#define STAT_TIMER (1UL << 27)
#define STAT_SCENARIO_B (1UL << 30)
#define STOP_PAD (1UL << 24)
#define STOP_SCE (1UL << 25)
#define STOP_BIT26 (1UL << 26)
#define STOP_OM (1UL << 27)
#define STOP_ESP (1UL << 28)
#define STOP_EM (1UL << 29)
#define STOP_SPL (1UL << 30)
#define STOP_PL (1UL << 31)
#define STOP_MASK (STOP_PAD | STOP_SCE | STOP_BIT26 | STOP_OM | STOP_ESP | STOP_EM | STOP_SPL | STOP_PL)
#define DOORDEMO_IDLE 0
#define DOORDEMO_WAIT 1
#define DOORDEMO_SCREEN 2
#define DOORDEMO_PLAYER_RESET 3
#define DOORDEMO_STOP 4
#define DOORDEMO_FADE_IN 5
#define DOORDEMO_HOLD 6
#define DOORDEMO_WINDOWS 7
#define BG_MODE_ROOM 0
#define BG_MODE_NONE 1
#define BG_MODE_CLEAR 2
#define BG_CHG_NONE 0
#define FADE_BLEND_SUB 2
#define FADE_MASK_RED 4
#define FADE_MASK_GREEN 2
#define FADE_MASK_BLUE 1
#define FADE_MASK_RGB (FADE_MASK_RED | FADE_MASK_GREEN | FADE_MASK_BLUE)
#define MESS_ON (1 << 7)
#define TASK_TITLE 0
#define TASK_SUB 1
#define TASK_MEM_CARD 1
#define TASK_DIEDEMO 2
#define TASK_CONFIG 4
#define TASK_ENDING 6
#define LOGO_SYNC_NONE 0
#define SKIP_NONE 0
#define SKIP_DEMO 1
#define PAD_SELECT 0x0100
#define KEY_STATUS 0x4000
#define PRINT_GREY 0
#define PRINT_GREEN 1
#define PRINT_RED 2
#define MOJI_PRI_FRONT 0
#define MOJI_PRI_TEXT 2
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CONFIRM 0x06
#define STAGE_1 0
#define ROOM_11C 28
#define GetStageRoom(stage, room) (((room) << 16) | (stage))
#define ST_TYPE_ITEM_GET 2
#define COMMON_FLG_6 6
#define COMMON_FLG_254 254
#define ZAPPING_EVENT_63 63
#define BOMB_FLG_ALL 0xFF

/**
 * Main in-game task loop: initializes the game session, then each frame runs the door-demo state
 * machine, player and enemy updates, collision, transform/primitive submission, the countdown timer
 * and event checks until the session ends, finally chaining back to the title.
 */
VOID gameTask(VOID)
{
    register GLOBAL* pG = &G;
    register SHORT Time_cnt;    // frame count within the timer second; counts frames after SYS_TIMER_EXPIRED
    register SHORT Col;         // timer's last digit: printed as is when counting down, Timer_col_tbl index when counting up

    Title_game_init();
    Task_sleep(1);
    Time_cnt = 0;
    G.Stop_flg = 0;
    Stop_bak = 0;
    Col = 8;
    if (!SysFlag(SYS_EX_BATTLE))
    {
        goto first;
    }
    if (!Flg_ck(G.SaveData.Common_flg, COMMON_FLG_254))
    {
        Task_execute(TASK_SUB, pEx_battle);
        Flg_on(G.SaveData.Common_flg, COMMON_FLG_254);
    }
    goto first;
    do
    {
        Game.Move_flg = 0;
        if (PauseCnt != 0)
        {
            goto trans;
        }
        if (SysFlag(SYS_TIMER_EXPIRED))
        {
            if (++Time_cnt == 16)
            {
                Task_lexecute(TASK_SUB, TASK_DIEDEMO);
                Moji.Mess_flg = 0;
                Time_cnt = -30000;
            }
            goto trans;
        }
        if (SysFlag(SYS_DEMO_MODE))
        {
            if (!Game.Doordemo_flg && pG->Pdemo_cnt > Demo.Pdemo_cnt)
            {
                pG->SaveData.Key_idx = Key_idx_last_2;
                G.Stop_flg |= STOP_MASK;
                if (SkipState != SKIP_NONE)
                {
                    FadeSet(0, FADE_BLEND_SUB, 2048, FADE_MASK_RGB, 1);
                }
                else
                {
                    FadeSet(0, FADE_BLEND_SUB, 512, FADE_MASK_RGB, 1);
                }
                Game.Doordemo_flg = DOORDEMO_SCREEN;
            }
        }
        switch (Game.Doordemo_flg)
        {
        case DOORDEMO_WAIT:
            if (MessageFlag(MESS_ON))
            {
                break;
            }
            if (!Fade_status(0))
            {
                break;
            }
            G.Stop_flg |= STOP_MASK;
            if (!StatFlag(STAT_STATUS_SCREEN) && !SysFlag(SYS_SAVE_GAME))
            {
                if (SysFlag(SYS_EX_BATTLE))
                {
                    if (BombFlag(pG->SaveData.Item_flg) == BOMB_FLG_ALL)
                    {
                        Flg_on(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63);
                    }
                    if (SysFlag(SYS_EX_BATTLE) && Flg_ck(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
                    {
                        goto ex_door;
                    }
                }
                G.System_flg |= SYS_FADE_OUT;
                BgSetMode(BG_MODE_NONE, 0, 0, 0);
            ex_door:
                pG->Stop_flg = 0;
                Stop_bak = 0;
                G.System_flg |= SYS_CURTAIN_OFF;
                Set_door();
                goto fade_in;
            }
            FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
            Game.Doordemo_flg = DOORDEMO_SCREEN;
        case DOORDEMO_SCREEN:
            if (!Fade_status(0))
            {
                break;
            }
            FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x7FFF, 255, 255, 255, (RECT*)NULL);
            Task_sleep(2);
            if (SysFlag(SYS_DEMO_MODE) && pG->Pdemo_cnt > Demo.Pdemo_cnt)
            {
                Snd_key_off_all();
                goto exit_loop;
            }
            pG->Stop_flg = 0;
            Stop_bak = 0;
            G.System_flg |= SYS_CURTAIN_OFF;
            if (StatFlag(STAT_STATUS_SCREEN))
            {
                if (SysFlag(SYS_CONFIG))
                {
                    G.System_flg &= ~SYS_CONFIG;
                    Task_lexecute(TASK_SUB, TASK_CONFIG);
                    Task_sleep(1);
                    Pl_set_packet();
                }
                else
                {
                    Task_execute(TASK_SUB, Status);
                    Task_sleep(1);
                }
                Stop_bak = *(ULONG*)&Game.Stop_bak_;
                *(ULONG*)&Game.Stop_bak_ = 0;
                G.Status_flg &= ~STAT_PL_BUSY;
                G.Status_flg &= ~STAT_STATUS_SCREEN;
            }
            else if (SysFlag(SYS_SAVE_GAME))
            {
                G.System_flg &= ~SYS_SAVE_GAME;
                Task_lexecute(TASK_SUB, TASK_MEM_CARD);
                Stop_bak = *(ULONG*)&Game.Stop_bak_;
                *(ULONG*)&Game.Stop_bak_ = 0;
                Task_sleep(1);
                G.System_flg &= ~SYS_MEM_CARD;
                Pl_set_packet();
                Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
                goto first;
            }
            Task_sleep(1);
            Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
        case DOORDEMO_PLAYER_RESET:
        first:
            pG->pEm = (ENEMY_WORK*)&pG->Player;
            *(LONG*)&pG->Player.Routine_0 = PL_R0_INIT;
            Player_move((ENEMY_WORK*)&pG->Player);
        fade_in:
            Stop_bak |= pG->Stop_flg;
            G.System_flg &= ~SYS_CURTAIN_OFF;
            G.Stop_flg |= (STOP_MASK & ~STOP_ESP);
            FadeSet(0, FADE_BLEND_SUB, -6144, FADE_MASK_RGB, 1);
            if (SysFlag(SYS_4TH_SURVIVOR) && *(ULONG*)&pG->SaveData.Stage_no == GetStageRoom(STAGE_1, ROOM_11C))
            {
                if (Time_cnt == 0)
                {
                    pG->SaveData.Count_down_timer--;
                    Time_cnt = 29;
                }
                else
                {
                    Time_cnt--;
                }
                Col = Time_cnt;
            }
            Game.Doordemo_flg = DOORDEMO_FADE_IN;
            break;
        case DOORDEMO_STOP:
            Game.Doordemo_flg = DOORDEMO_FADE_IN;
            G.Stop_flg |= STOP_MASK;
            break;
        case DOORDEMO_FADE_IN:
            if (!Fade_status(0))
            {
                Game.Doordemo_flg = DOORDEMO_IDLE;
                pG->Stop_flg = Stop_bak;
            }
            break;
        case DOORDEMO_HOLD:
            while (Game.Doordemo_flg == DOORDEMO_HOLD)
            {
                Task_sleep(1);
            }
            break;
        case DOORDEMO_WINDOWS:
            Task_execute(TASK_SUB, Windows);
            Game.Doordemo_flg = DOORDEMO_IDLE;
            goto loop_end;
        }
        if (StatFlag(STAT_SKIP_UPDATE))
        {
            goto ev_check;
        }
        if (StatFlag(STAT_TIMER))
        {
            register ULONG Flg = PRINT_GREEN; // Print14 colour, red under one minute
            if (SysFlag(SYS_4TH_SURVIVOR))
            {
                if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER))
                {
                    Time_cnt = 0;
                    Col = 0;
                    pG->SaveData.Count_down_timer++;
                }
                // Print14 variadic words go on the stack (PRINT14_VA)
                ((PRINT14_VA)Print14)(0x68, 0x20, PRINT_GREY, MOJI_PRI_TEXT, D_800109A4, (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), (SHORT)(Time_cnt / 3), Timer_col_tbl[(SHORT)(Col % 9)]);
                if (pG->SaveData.Count_down_timer == 5999 && Time_cnt == 27)
                {
                    goto col_reset;
                }
                if (!Game.Doordemo_flg && Fade_status(0) && *(ULONG*)&pG->SaveData.Stage_no != GetStageRoom(STAGE_1, ROOM_11C))
                {
                    Col = ++Time_cnt;
                }
                goto normal;
            }
            if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER))
            {
                Time_cnt = 0;
                Col = 8;
                pG->SaveData.Count_down_timer--;
            }
            if (pG->SaveData.Count_down_timer < 60)
            {
                Flg = PRINT_RED;
            }
            if (pG->SaveData.Count_down_timer >= 0)
            {
                ((PRINT14_VA)Print14)(0x68, 0x20, Flg, MOJI_PRI_TEXT, D_800109A4, (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), 9 - (SHORT)(Time_cnt / 3), Col);
            }
            else
            {
                Print14(104, 32, PRINT_RED, MOJI_PRI_FRONT, D_800109B4);
            }
            if (pG->SaveData.Count_down_timer < 0)
            {
                if (!Game.Doordemo_flg && Fade_status(0) && Task_status(TASK_SUB) == TCB_FREE)
                {
                    G.Status_flg &= ~STAT_TIMER;
                    Time_cnt = 0;
                    G.System_flg |= SYS_TIMER_EXPIRED;
                    Col = 0;
                }
                goto trans;
            }
            if (!Game.Doordemo_flg && Fade_status(0))
            {
                Time_cnt++;
                if ((Col -= 3) <= 0)
                {
                col_reset:
                    Col = 8;
                }
            }
        }
    normal:
        Status_bak = pG->Status_flg;
        if (pG->Front_func)
        {
            pG->Front_func();
        }
        if (!StatFlag(STAT_CAM_LOCK))
        {
            Cut_check(0);
        }
        Sce_scheduler();
        if (Task_status(TASK_SUB) == TCB_FREE)
        {
            if (pG->SaveData.Cut_no == pG->Next_cut_no && Main.Bg_chg_flg == BG_CHG_NONE && !Game.Doordemo_flg && !StatFlag(STAT_PL_BUSY) && !StopFlag(STOP_PAD) && !pG->Player.Damage_cnt && !SysFlag(SYS_GAME_OVER | SYS_MOVIE))
            {
                if (KeyTrgPad1(PAD_SELECT) && !StatFlag(STAT_STATUS_SCREEN))
                {
                    G.System_flg |= SYS_CONFIG;
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
                if (KeyPress(KEY_STATUS) && !StatFlag(STAT_CINESCO))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
                if (StatFlag(STAT_STATUS_SCREEN))
                {
                    G.Status_flg |= STAT_PL_BUSY;
                    Game.Doordemo_flg = DOORDEMO_WAIT;
                    Game.Stop_bak_ = pG->Stop_flg;
                    G.Stop_flg |= STOP_MASK;
                    if (St.St_type != ST_TYPE_ITEM_GET)
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, (VECTOR*)NULL);
                    }
                    goto trans;
                }
            }
        }
        {
            register ENEMY_WORK* pEm;
            register ENEMY_WORK** ppEm;
            register LONG x;            // enemy x minus player x
            register LONG z;            // enemy z minus player z
            register ENEMY_WORK* pPl;   // player work as an enemy slot

            SetSpadStack();
            Game.Move_flg |= 1;
            pPl = (ENEMY_WORK*)&pG->Player;
            pG->Room_enemy_flg &= 0xFF;
            for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++)
            {
                pG->pEm = pEm = *ppEm;
                if ((pEm->Be_flg & EM_BE_ENABLED) && !(pEm->Type & EM_TYPE_STOP_FLG))
                {
                    x = pEm->Pos_x - pPl->Pos_x;
                    z = pEm->Pos_z - pPl->Pos_z;
                    pEm->L_pl = SquareRoot0(x * x + z * z);
                    pG->Em_move_tbl[pEm->Id - PLD_COUNT](pEm);
                }
            }
            pG->pEm = pEm = (ENEMY_WORK*)&pG->Player;
            if (!(pG->Player.Type & EM_TYPE_STOP_FLG))
            {
                Player_move(pEm);
                Oba_ck_em2(pEm);
                Sca_ck_em(pEm, SCA_PL);
                Set_front_pos(pEm);
                V.vx = pG->Player.Fpos_x;
                V.vz = pG->Player.Fpos_z;
                pG->Player.Sca_info |= Sca_ck_hit(&V, 450, 1 << pG->Player.nFloor, SCA_PL) << PL_SCA_FRONT_SHIFT;
            }
        }
        Om_move();
        Sce_at();
        if (pG->Back_func)
        {
            pG->Back_func();
        }
        ResetSpadStack();
    ev_check:
        if (SysFlag(SYS_GAME_OVER) && Task_status(TASK_SUB) == TCB_FREE && Main.Bg_chg_flg == BG_CHG_NONE && G.SaveData.Cut_no == G.Next_cut_no)
        {
            Task_lexecute(TASK_SUB, TASK_DIEDEMO);
            G.System_flg &= ~SYS_GAME_OVER;
        }
    trans:
        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            Mirror_matrix_set();
        }
        if (!SysFlag(SYS_PSP_OFF))
        {
            Psp_trans();
        }
        SetSpadStack();
        if (Game.Plight_flg & 1)
        {
            Gun_light_set();
        }
        {
            register ENEMY_WORK* pEm;
            register ENEMY_WORK** ppEm;
            for (ppEm = &pG->pEnemy[0]; ppEm != pG->ppEnemy_end; ppEm++)
            {
                pG->pEm = pEm = *ppEm;
                if (pEm->Be_flg & EM_BE_ENABLED)
                {
                    register KAGE_WORK* pKage = (KAGE_WORK*)pEm->pKage_work;
                    if (pEm == (ENEMY_WORK*)&pG->Player)
                    {
                        Kofs.vx = pG->Player.Kage_ofs;
                        Kofs.vz = 0;
                        Rot_vector(pG->Player.Cdir_y, &Kofs, &Kofs);
                        Kpos.vx = pKage->pPos->vx + Kofs.vx;
                        Kpos.vy = pKage->pPos->vy;
                        Kpos.vz = pKage->pPos->vz + Kofs.vz;
                        pG->Player.Ground = (SHORT)Sca_get_ground(&Kpos, 0, SCA_GROUND(pG->Player.Sc_id), SCA_GROUND_OM);
                    }
                    else
                    {
                        pEm->Ground = (SHORT)Sca_get_ground(pKage->pPos, 0, SCA_GROUND(pEm->Sc_id), SCA_GROUND_OM);
                    }
                    if (pEm->pTbefore_func)
                    {
                        pEm->pTbefore_func(pEm);
                    }
                    Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR*)&pEm->Pos_x);
                    if (StatFlag(STAT_MIRROR_MATRIX))
                    {
                        Mirror_trans(pEm);
                    }
                    MulKage(pKage, pEm->Ground, pEm->Cdir_y, (pEm->Be_flg & KAGE_MASK) >> EM_BE_SHADOW_SHIFT);
                    if (pEm->pTafter_func)
                    {
                        pEm->pTafter_func(pEm);
                    }
                    pEm->Old_x = pEm->Pos_x;
                    pEm->Old_y = pEm->Pos_y;
                    pEm->Old_z = pEm->Pos_z;
                    pEm->Old_x2 = pEm->Atd[0].X;
                    pEm->Old_y2 = pEm->Atd[0].Y;
                    pEm->Old_z2 = pEm->Atd[0].Z;
                }
            }
        }
        if (Game.Plight_flg)
        {
            Gun_light_reset();
        }
        Kage_work_sort();
        Kage_work9_sort();
        Om_trans();
        if (Game.Move_flg)
        {
            Esp_move();
        }
        Prim_trans();
        Scr_effect();
        ResetSpadStack();
    loop_end:
        if (SysFlag(SYS_ENDING))
        {
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        }
        Task_sleep(1);
        if (SysFlag(SYS_ENDING))
        {
            Task_lchain(TASK_ENDING);
        }
    } while (SysFlag(SYS_IN_GAME));
    if (!SysFlag(SYS_4TH_SURVIVOR) && !StatFlag(STAT_SCENARIO_B) && SysFlag(SYS_NEW_GAME_DIED | SYS_NEW_GAME) == SYS_NEW_GAME && !Flg_ck(pG->SaveData.Common_flg, COMMON_FLG_6) && !pG->SaveData.Save_cnt)
    {
        G.System_flg |= SYS_NEW_GAME_DIED;
    }
exit_loop:
    Pad_vib_init();
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    if (SysFlag(SYS_DEMO_MODE) && SkipState == SKIP_NONE)
    {
        Init_global();
        LogoSync = LOGO_SYNC_NONE;
        G.System_flg |= SYS_INTRO_PENDING;
        Task_execute(TASK_SUB, Game_pad_wait_task);
    }
    else
    {
        SkipState = SKIP_DEMO;
        Init_global();
    }
    Task_lchain(TASK_TITLE);
}
