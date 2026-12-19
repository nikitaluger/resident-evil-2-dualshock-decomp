/* identical to func_80195A38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned int ULONG;
typedef short SHORT;
typedef int LONG;
typedef char CHAR;
typedef signed char SCHAR;

typedef struct ITEM_WORK { UCHAR b[4]; } ITEM_WORK;

typedef struct EX_RECORD
{
    USHORT Chara_no;
    SHORT Recorded;
    ULONG Time[3];
} EX_RECORD;

typedef struct EX_BATTLE
{
    UCHAR Result_on;
    UCHAR Open_level;
    UCHAR Level;
    UCHAR Chara_no;
    EX_RECORD Rec[3];
    ULONG Run_time[3];
} EX_BATTLE;

typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR pad0[4];
    UCHAR Id;
    UCHAR pad1[0x38 - 9];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    UCHAR pad2[0x76 - 0x4A];
    SHORT Cdir_y;
    UCHAR pad3[0x106 - 0x78];
    UCHAR nFloor;
    UCHAR pad4[0x118 - 0x107];
    SHORT Sca_old_x;
    UCHAR pad5[0x156 - 0x11A];
    SHORT Life;
    UCHAR pad6[0x1C2 - 0x158];
    SHORT Ground;
    UCHAR pad7[0x218 - 0x1C4];
    USHORT Poison_timer;
    UCHAR Poison_down;
    UCHAR pad8[1];
} PLAYER_WORK;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x208];
    UCHAR Max_item_num;
    UCHAR Stereo;
    UCHAR Pl_id;
    UCHAR Save_area;
    UCHAR pad1[0x20E - 0x20C];
    UCHAR Key_idx;
    UCHAR pad2[0x218 - 0x20F];
    UCHAR Equip_id;
    UCHAR Equip_no;
    SHORT Pl_life;
    UCHAR pad3[0x222 - 0x21C];
    SHORT Pl_pos_x;
    SHORT Pl_pos_y;
    SHORT Pl_pos_z;
    ULONG Weapon_mugen;
    UCHAR pad4[0x378 - 0x22C];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT Cut_no;
    SHORT Room_no_old;
    UCHAR pad5[0x384 - 0x380];
    SHORT Player_life;
    SHORT Sce_timer;
    UCHAR pad6[0x598 - 0x388];
    ITEM_WORK Item_work[11];
    UCHAR pad7[0x6DC - (0x598 + 0x2C)];
    USHORT Pl_cdir_y;
    UCHAR pad7b[0x6DF - 0x6DE];
    UCHAR Spl_poison;
    USHORT Spl_life;
    USHORT Ex_open_level;
    UCHAR pad8[0x754 - 0x6E4];
    EX_RECORD Ex_rec[3];
    ULONG Ex_run_time[3];
} SAVE_DATA;

typedef struct ENEMY_WORK ENEMY_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x2140];
    UCHAR *pFree_work_head;
    UCHAR *pFree_work;
    UCHAR pad1[0x23F4 - 0x2148];
    ULONG Game_time_offset;
    UCHAR Cbuf_id;
    UCHAR Sound_mode;
    UCHAR pad3[0x398C - 0x23FA];
    ULONG System_flg;
    UCHAR pad4[0x399E - 0x3990];
    UCHAR Save_dat;
    UCHAR pad5[0x39B0 - 0x399F];
    EX_BATTLE Ex_battle;
    ULONG Status_flg;
    UCHAR pad6[0x3A10 - 0x39F4];
    PLAYER_WORK Player;
    ENEMY_WORK *pEnemy[34];
    UCHAR pad7[0x82B8 - 0x3CB4];
    UCHAR Font_type;
    UCHAR Vib_stop_flg;
    UCHAR pad8[2];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct PDEMO
{
    UCHAR Stage_no;
    UCHAR Room_no;
    UCHAR Cut_no;
    UCHAR Equip_id;
    UCHAR Equip_no;
    UCHAR Key_idx;
    UCHAR Player_id;
    UCHAR Dummy;
    ITEM_WORK Item_wk[11];
    USHORT Pdemo_cnt;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    SHORT Cdir_y;
    USHORT Padd[900];
} PDEMO;

typedef struct GAME_MIN { UCHAR Doordemo_flg; } GAME_MIN;
typedef struct MAIN_MIN
{
    UCHAR Vloop;
    UCHAR Bg_chg_flg;
    UCHAR pad[0x13C - 2];
    UCHAR Key_idx;
    UCHAR Scrl_type;
} MAIN_MIN;
typedef struct ST_MIN
{
    UCHAR Equip_item_no;
    UCHAR pad;
    UCHAR Equip_item_id;
} ST_MIN;

extern GLOBAL D_800CC1A0;
extern PDEMO D_800DF348;
extern GAME_MIN D_800DF300;
extern MAIN_MIN D_800DFBD2;
extern ST_MIN D_800D5BB0;
extern UCHAR D_800D760C;
extern UCHAR D_800DFD13;
extern UCHAR D_800DFA8E;
extern UCHAR D_800E86F4;
extern UCHAR D_8019705B;
extern UCHAR D_80196AA4[];
extern UCHAR D_801967AC[];
extern USHORT D_80196A88[6];

#define G D_800CC1A0
#define Demo D_800DF348
#define Game D_800DF300
#define Main D_800DFBD2
#define St D_800D5BB0
#define Ex_demo_skip D_800D760C
#define SkipState D_800DFD13
#define Key_idx_last_2 D_800DFA8E
#define Ex_battle_life D_80196AA4
#define Ti_Ex_cur D_8019705B

#define DOORDEMO_PLAYER_RESET 3
#define BG_MODE_CLEAR 2
#define BG_MODE_ROOM 0
#define BG_CHG_NEW_CUT 1
#define SAV_DATA_LEON_A 0
#define SAV_DATA_LEON_B 1
#define SAV_DATA_CLAIRE_A 2
#define SAV_DATA_CLAIRE_B 3
#define SAV_DATA_4TH_SURVIVOR 4
#define SAV_DATA_EX_BATTLE 5
#define STAGE_1 0
#define STAGE_3 2
#define STAGE_6 5
#define PLD_00 0x00
#define PLD_01 0x01
#define PLD_0B 0x0B
#define PLD_0C 0x0C
#define PLD_0D 0x0D
#define PLD_0E 0x0E
#define ANGLE_180 2048
#define AREA_15 15
#define AREA_16 16
#define TASK_SUB 1
#define TASK_SELECT 3
#define TASK_OPENING 5
#define SYS_TOFU_SURVIVOR (1UL << 0)
#define SYS_4TH_SURVIVOR (1UL << 3)
#define SYS_EASY_MODE (1UL << 5)
#define SYS_DEMO_MODE (1UL << 13)
#define SYS_NEW_GAME (1UL << 17)
#define SYS_EX_BATTLE (1UL << 24)
#define SYS_IN_GAME (1UL << 30)
#define STAT_4TH_SURVIVOR (1UL << 25)
#define STAT_EASY_MODE (1UL << 26)
#define STAT_SCENARIO_B (1UL << 30)
#define STAT_PLAYER (1UL << 31)
#define SOUND_MODE_MONO (1UL << 0)
#define SOUND_MODE_CHEAT (1UL << 5)
#define SOUND_MODE_MANUAL_AIM (1UL << 6)
#define MUGEN_BIT(id) (0x80000000UL >> (id))
#define MUGEN_CHEAT ((0xFFFFFFFFUL << (31 - 23)) & ~MUGEN_BIT(18))
#define MUGEN_MANUAL_AIM MUGEN_BIT(31)
#define ITEM_18 18
#define EX_PL_LEON 0
#define EX_PL_CLAIRE 1
#define EX_PL_ADA 2
#define EX_PL_CHRIS 3
#define EM_BE_ENABLED 1
#define CORE_VB_READ 4
#define SKIP_NONE 0
#define MESS_ON (1 << 7)
#define TI_MSG_ATTR 0x4C02
#define MOJI_PROPORTIONAL (1 << 14)
#define MESS_SRC_PTR (3 << 10)
#define MOJI_PRI_TEXT 2

#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define MessageFlag(mask) (D_800E86F4 & (mask))
#define MessageSet(x, y, attr, no, stop) func_8002FE54(((x) | ((y) << 16)), (attr), (ULONG)(no), (stop))
#define OpeningMessage(i) (D_801967AC + D_80196A88[(i)])
#define BgSetMode(mode, r, g, b) func_8002BDA8((mode), (((r) << 16) | ((g) << 8) | (b)))
#define Fade_off(slot) func_8002C324((slot))
#define Task_lexecute(a, b) func_80031E9C((a), (b))
#define Task_sleep(n) func_80031FB0((n))
#define Memcpy(d, s, n) func_800769B8((d), (s), (n))
#define VSync(x) func_80085E58((x))
#define Snd_sys_core_set(a, b) func_800599D8((a), (b))
#define Cut_change(no) func_8002C7C8((no))
#define Cut_check(no) func_8002C6D0((no))

void func_8002BDA8(s32, s32);
void func_8002C324(s32);
void func_8002C6D0(s32);
void func_8002C7C8(s32);
void func_80031E9C(s32, s32);
void func_80031FB0(s32);
void func_8002FE54(s32, s32, ULONG, s32);
void func_80059880(void);
void func_800599D8(s32, s32);
void func_8001BABC(void);
void func_8001B274(void);
void func_8004A398(void);
void func_80077654(void);
void func_8003BB0C(void *);
void func_80077690(void);
void func_8005E3F4(void);
void func_8001633C(void);
void func_8001645C(void);
void func_8005298C(void);
void func_80049E20(void);
void func_80068040(void);
void func_8006845C(void);
void func_800769B8(void *, void *, s32);
s32 func_80085E58(s32);
void func_800529D4(void);
void func_80193FCC(void);

VOID func_80195A50(VOID)
{
    register GLOBAL* g;

    Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
    Ex_demo_skip = 1;
    Main.Scrl_type = 0;
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    Fade_off(0);
    g = &G;
    g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & SOUND_MODE_MONO;
    if (StatFlag(STAT_PLAYER))
    {
        G.Save_dat = SAV_DATA_CLAIRE_A;
    }
    else
    {
        G.Save_dat = SAV_DATA_LEON_A;
    }
    if (StatFlag(STAT_SCENARIO_B))
    {
        g->Save_dat++;
    }
    if (SysFlag(SYS_4TH_SURVIVOR))
    {
        g->Save_dat = SAV_DATA_4TH_SURVIVOR;
        G.Status_flg |= STAT_4TH_SURVIVOR;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        g->Save_dat = SAV_DATA_EX_BATTLE;
    }
    if (SysFlag(SYS_EX_BATTLE | SYS_NEW_GAME) == (SYS_EX_BATTLE | SYS_NEW_GAME))
    {
        Task_lexecute(TASK_SUB, TASK_SELECT);
    }
    Task_sleep(1);
    if (!SysFlag(SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_4TH_SURVIVOR))
    {
        Task_lexecute(TASK_SUB, TASK_OPENING);
        Task_sleep(1);
    }
    if (SysFlag(SYS_NEW_GAME))
    {
        if (SysFlag(SYS_4TH_SURVIVOR))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(4), 0);
        }
        else if (!SysFlag(SYS_EX_BATTLE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(0), 0);
        }
    }
    else
    {
        if (SysFlag(SYS_EX_BATTLE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(5), 0);
        }
        else if (SysFlag(SYS_DEMO_MODE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(3), 0);
        }
        else if (g->SaveData.Save_area >= AREA_15 && g->SaveData.Save_area <= AREA_16)
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(0), 0);
            }
            else
            {
                MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(1), 0);
            }
        }
        else
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(2), 0);
        }
    }
    if (SysFlag(SYS_NEW_GAME))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            G.Status_flg |= STAT_EASY_MODE;
        }
        func_80193FCC();
        if (SysFlag(SYS_4TH_SURVIVOR))
        {
            g->SaveData.Stage_no = STAGE_3;
            g->SaveData.Room_no = 4;
            g->SaveData.Cut_no = 3;
            g->Player.Pos_x = -7423;
            g->Player.Pos_y = 0;
            g->Player.Pos_z = -24492;
            g->Player.Cdir_y = ANGLE_180;
            g->Player.nFloor = 0;
            if (SysFlag(SYS_TOFU_SURVIVOR))
            {
                g->Player.Id = PLD_0D;
                g->Player.Life = 400;
            }
            else
            {
                g->Player.Id = PLD_0C;
                g->Player.Life = 200;
            }
        }
        else if (SysFlag(SYS_EX_BATTLE))
        {
            g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
            g->SaveData.Ex_open_level = (USHORT)g->Ex_battle.Open_level;
            g->SaveData.Sce_timer = Ti_Ex_cur + 1;
            Memcpy(g->SaveData.Ex_rec, g->Ex_battle.Rec, 60);
            g->SaveData.Stage_no = STAGE_6;
            g->Font_type = 9;
            g->SaveData.Room_no = 18;
            g->SaveData.Cut_no = 1;
            g->Player.Pos_x = -17674;
            g->Player.Pos_z = -7923;
            g->Player.Cdir_y = -1707;
            g->Player.Pos_y = 0;
            g->Player.nFloor = 0;
            g->Player.Life = 200;
            func_800529D4();
        }
        else
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                g->Player.Pos_x = 18802;
                g->Player.Pos_z = -3164;
                g->SaveData.Stage_no = STAGE_1;
                g->SaveData.Room_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = ANGLE_180;
                g->Player.nFloor = 0;
            }
            else
            {
                g->SaveData.Room_no = 4;
                g->Player.Pos_x = -17920;
                g->Player.Pos_z = -21722;
                g->SaveData.Stage_no = STAGE_1;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 400;
                g->Player.nFloor = 0;
            }
            g->SaveData.Spl_life = 200;
            g->SaveData.Spl_poison = 0;
            g->Player.Id = PLD_00;
            if (StatFlag(STAT_PLAYER))
            {
                g->Player.Id = PLD_01;
            }
            g->SaveData.Pl_life = 200;
            g->Player.Life = 200;
        }
        g->Player.Poison_timer = 0;
        g->Player.Poison_down = 0;
        g->Player.Old_x = g->Player.Sca_old_x = (SHORT)g->Player.Pos_x;
        g->Player.Old_z = g->Player.Sca_old_x = (SHORT)g->Player.Pos_z;
        g->Player.Ground = (SHORT)g->Player.Pos_y;
        g->SaveData.Key_idx = Main.Key_idx;
        func_80068040();
    }
    else
    {
        if (SysFlag(SYS_DEMO_MODE))
        {
            G.System_flg &= ~SYS_EASY_MODE;
            g->SaveData.Max_item_num = 8;
            G.Status_flg &= ~STAT_EASY_MODE;
            g->SaveData.Stage_no = (SHORT)Demo.Stage_no;
            g->SaveData.Room_no = (SHORT)Demo.Room_no;
            g->SaveData.Cut_no = (SHORT)Demo.Cut_no;
            g->SaveData.Equip_id = Demo.Equip_id;
            St.Equip_item_id = g->SaveData.Equip_id;
            g->SaveData.Equip_no = Demo.Equip_no;
            St.Equip_item_no = g->SaveData.Equip_no;
            g->Player.Id = Demo.Player_id;
            g->Player.Pos_x = (LONG)Demo.Pos_x;
            g->Player.Pos_y = (LONG)Demo.Pos_y;
            g->Player.Pos_z = (LONG)Demo.Pos_z;
            g->Player.Cdir_y = Demo.Cdir_y;
            g->Player.nFloor = Demo.Pos_y / -0x708;
            Memcpy(g->SaveData.Item_work, Demo.Item_wk, 44);
            g->SaveData.Pl_life = 200;
            g->Player.Life = g->SaveData.Pl_life;
            SkipState = SKIP_NONE;
            Key_idx_last_2 = g->SaveData.Key_idx;
            g->SaveData.Key_idx = Demo.Key_idx;
        }
        else
        {
            g->Player.Id = g->SaveData.Pl_id;
            g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
            g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
            g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
            g->Player.Cdir_y = g->SaveData.Pl_cdir_y;
            g->Player.Life = g->SaveData.Pl_life;
            g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
            if (SysFlag(SYS_EX_BATTLE))
            {
                g->Font_type = 9;
            }
        }
        g->SaveData.Room_no_old = 255;
    }
    func_8006845C();
    if ((g->Sound_mode & SOUND_MODE_CHEAT) != 0)
    {
        g->SaveData.Weapon_mugen |= MUGEN_CHEAT;
    }
    else
    {
        g->SaveData.Weapon_mugen &= MUGEN_BIT(ITEM_18) | MUGEN_MANUAL_AIM;
    }
    switch (g->Save_dat)
    {
    case SAV_DATA_LEON_A:
    case SAV_DATA_LEON_B:
        func_800599D8(PLD_00, CORE_VB_READ);
        break;
    case SAV_DATA_CLAIRE_A:
    case SAV_DATA_CLAIRE_B:
        func_800599D8(PLD_01, CORE_VB_READ);
        break;
    case SAV_DATA_4TH_SURVIVOR:
        if (SysFlag(SYS_TOFU_SURVIVOR))
        {
            func_800599D8(PLD_0D, CORE_VB_READ);
        }
        else
        {
            func_800599D8(PLD_0C, CORE_VB_READ);
        }
        break;
    case SAV_DATA_EX_BATTLE:
        switch (Ex_battle_life[g->Player.Id])
        {
        case EX_PL_LEON:
            func_800599D8(PLD_00, CORE_VB_READ);
            break;
        case EX_PL_CLAIRE:
            func_800599D8(PLD_01, CORE_VB_READ);
            break;
        case EX_PL_ADA:
            func_800599D8(PLD_0E, CORE_VB_READ);
            break;
        case EX_PL_CHRIS:
            func_800599D8(PLD_0B, CORE_VB_READ);
            break;
        }
        break;
    }
    func_80059880();
    func_8001BABC();
    func_8001B274();
    func_8004A398();
    g->pEnemy[0] = (ENEMY_WORK*)&g->Player;
    g->Player.Be_flg = EM_BE_ENABLED;
    g->pFree_work = g->pFree_work_head;
    func_80077654();
    func_8003BB0C(&g->Player);
    func_80077690();
    func_8005E3F4();
    func_8001633C();
    func_8001645C();
    func_8005298C();
    func_80049E20();
    while (MessageFlag(MESS_ON))
    {
        func_80031FB0(1);
    }
    G.System_flg |= SYS_IN_GAME;
    g->Game_time_offset = func_80085E58(-1);
    Main.Vloop = 2;
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    func_8002C7C8((LONG)g->SaveData.Cut_no);
    func_8002C6D0(1);
    Ex_demo_skip = 0;
}
