/* identical to runDoorTransition in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct AT_DATA
{
    LONG X; LONG Y; LONG Z;
    USHORT W; USHORT D;
    SHORT Ofs_x; SHORT Ofs_z; SHORT Ofs_y;
    USHORT At_w; USHORT At_d; USHORT At_h;
    SHORT Atw_x; SHORT Atw_z;
} AT_DATA;
typedef struct SCA_DATA { UCHAR pad[0x40]; } SCA_DATA;
typedef struct PARTS_W { UCHAR pad[0xAC]; } PARTS_W;
typedef struct IN_DOOR_WORK
{
    SHORT Next_pos_x;
    SHORT Next_pos_y;
    SHORT Next_pos_z;
    SHORT Next_cdir_y;
    UCHAR Next_stage;
    UCHAR Next_room;
    UCHAR Next_cut;
    UCHAR Next_nfloor;
    UCHAR Dtex_type;
    UCHAR Door_type;
    UCHAR Knock_type;
    UCHAR Key_id;
    UCHAR Key_type;
    UCHAR Free;
} IN_DOOR_WORK;
typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id; UCHAR Sc_id; UCHAR At_obj_no; UCHAR At_sce_no;
    UCHAR Work_no; UCHAR At_em_no;
    USHORT At_em_flg;
    UCHAR pad0[0x38 - 0x10];
    LONG Pos_x; LONG Pos_y; LONG Pos_z;
    SHORT Old_x; SHORT Old_y; SHORT Old_z;
    SHORT Old_x2; SHORT Old_y2; SHORT Old_z2;
    UCHAR pad1[0x76 - 0x50];
    SHORT Cdir_y;
    UCHAR pad2[0x106 - 0x78];
    UCHAR nFloor;
    UCHAR pad3[0x118 - 0x107];
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    UCHAR pad4[0x1C2 - 0x11C];
    SHORT Ground;
    UCHAR pad5[0x21C - 0x1C4];
} PLAYER_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0x234];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT Cut_no;
    SHORT Room_no_old;
    UCHAR pad1[0x444 - 0x23C];
    ULONG Zapping_flg[2];
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x2368];
    IN_DOOR_WORK* pSce_aot_on;
    UCHAR pad1[0x398C - 0x236C];
    ULONG System_flg;
    UCHAR pad2[0x39F0 - 0x3990];
    ULONG Status_flg;
    UCHAR pad3[0x3A0A - 0x39F4];
    UCHAR Next_cut_no;
    UCHAR pad4[0x3A10 - 0x3A0B];
    PLAYER_WORK Player;
    UCHAR pad5[0x8400 - 0x3C2C];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
typedef struct DOOR_EX_WORK
{
    UCHAR pad[0x3E];
    UCHAR rno;
} DOOR_EX_WORK;
extern DOOR_EX_WORK g_doorWork;
#define Dworkext g_doorWork
extern UCHAR gBgChangeFlag;
#define SYS_EX_BATTLE 0x01000000UL
#define SYS_DOOR 0x02000000UL
#define STAT_DOOR_LOAD 0x00020000UL
#define STAT_BG_CLEAR 0x00400000UL
#define TASK_SUB 1
#define BG_MODE_ROOM 0
#define BG_MODE_CLEAR 2
#define BG_CHG_NEW_CUT 1
#define ZAPPING_EVENT_63 63
#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define GetRoom(stage, room) (((stage) + 1) * 256 + (room))
#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define BgSetMode(mode, r, g, b) bgSetMode((mode), RGB((r), (g), (b)))
VOID clearPadVibration(VOID);
VOID initBattleModeDoorData(VOID);
VOID bgSetMode(ULONG Mode, ULONG Rgb);
VOID startTaskSlot();
VOID taskSleep(ULONG n);
VOID loadDoorSound(VOID);
ULONG checkBitFlag(ULONG* p, ULONG x);
VOID loadStageModule(VOID);
VOID doorTransitionBgmWait(VOID);
VOID initShadowPolyFt4s(VOID);
VOID clearKageWork9Flags(VOID);
VOID setupRoom(VOID);
ULONG vcutTriggerCheck(ULONG Flg);
VOID runDoorTransitionSteps(VOID);
VOID runDoorTransitionStepTask(VOID);
/**
 * Runs a door transition: applies the pending door's next position, floor, facing and room to the
 * player and save data, loads the new room, and waits for the door tasks to finish. Also handles the
 * battle-mode shortcut that skips the door animation.
 */
VOID runDoorTransition(VOID)
{
    GLOBAL* pG;

    clearPadVibration();
    pG = &G;
    if (SysFlag(SYS_EX_BATTLE))
    {
        initBattleModeDoorData();
    }
    G.System_flg |= SYS_DOOR;
    if (!SysFlag(SYS_EX_BATTLE) || !checkBitFlag(pG->SaveData.Zapping_flg, ZAPPING_EVENT_63))
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        startTaskSlot(TASK_SUB, runDoorTransitionSteps);
        taskSleep(1);
        loadDoorSound();
        taskSleep(1);
    }
    else
    {
        Dworkext.rno = 0;
        G.Next_cut_no = G.SaveData.Cut_no;
        startTaskSlot(TASK_SUB, runDoorTransitionStepTask);
        while (SysFlag(SYS_DOOR))
        {
            if (Dworkext.rno == 4)
            {
                break;
            }
            taskSleep(1);
        }
    }
    G.Player.Pos_x = G.Player.Sca_old_x = G.Player.Old_x = G.pSce_aot_on->Next_pos_x;
    G.Player.Pos_y = G.Player.Old_y = G.pSce_aot_on->Next_pos_y;
    G.Player.Pos_z = G.Player.Sca_old_z = G.Player.Old_z = G.pSce_aot_on->Next_pos_z;
    G.Player.Cdir_y = G.pSce_aot_on->Next_cdir_y;
    G.Player.nFloor = G.pSce_aot_on->Next_nfloor;
    G.Player.Ground = -(G.Player.nFloor * 1800);
    G.SaveData.Cut_no = G.Next_cut_no = G.pSce_aot_on->Next_cut;
    G.SaveData.Room_no_old = GetRoom(G.SaveData.Stage_no, G.SaveData.Room_no);
    G.SaveData.Room_no = G.pSce_aot_on->Next_room;
    if (G.SaveData.Stage_no != G.pSce_aot_on->Next_stage % 9)
    {
        G.SaveData.Stage_no = G.pSce_aot_on->Next_stage % 9;
        loadStageModule();
    }
    while (StatFlag(STAT_DOOR_LOAD))
    {
        taskSleep(1);
    }
    doorTransitionBgmWait();
    initShadowPolyFt4s();
    clearKageWork9Flags();
    setupRoom();
    while (SysFlag(SYS_DOOR))
    {
        taskSleep(1);
    }
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    vcutTriggerCheck(1);
    gBgChangeFlag = BG_CHG_NEW_CUT;
    taskSleep(1);
    if (StatFlag(STAT_BG_CLEAR))
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        G.Status_flg &= ~STAT_BG_CLEAR;
    }
}
