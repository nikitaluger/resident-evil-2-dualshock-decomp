/* identical to initSelectScreen in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    SPRT2 Prim[30];
    SCHAR Cursor_no;
    UCHAR Blink_cnt;
    UCHAR Blink_dir;
    UCHAR Flg;
    UCHAR *pHeap;
    void *pMoji;
} SELECT;

typedef struct SELECT_EM_SET {
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    UCHAR Id;
    UCHAR Pad13;
} SELECT_EM_SET;

typedef struct ENEMY_WORK ENEMY_WORK;

typedef struct {
    UCHAR pad0[0x2144];
    UCHAR *pFree_work;
    UCHAR pad1[0x3C2C - 0x2148];
    ENEMY_WORK *pEnemy[34];
    UCHAR pad2[0x82BC - 0x3C2C - 34 * 4];
    struct {
        UCHAR pad0[0x6E2];
        USHORT Ex_open_level;
    } SaveData;
} GLOBAL_FULL;

struct ENEMY_WORK {
    s32 Be_flg;
    UCHAR pad4[4];
    UCHAR Id;
    UCHAR pad9[0x248 - 9];
};

typedef struct {
    UCHAR Vloop;
    UCHAR Bg_chg;
    UCHAR pad2[0x13D - 2];
    UCHAR Scrl_type;
} MAIN_WORK;

typedef struct {
    UCHAR Main;
    UCHAR Sub;
} BGMCTR;

typedef struct {
    UCHAR Flg;
    UCHAR Ctrl;
    SCHAR Seq_no;
    SCHAR Vab_id;
    SHORT Vol_l;
    SHORT Vol_r;
} SEQCTR;

extern SELECT g_selectWork;
extern GLOBAL_FULL gGpuWork;
extern MAIN_WORK gStatusScreenBgFlag;
extern SEQCTR gSeqCounter[3];
extern UCHAR *gBgmCtrl;
extern SELECT_EM_SET D_801C2B80[4];

#define Select_wk g_selectWork
#define G gGpuWork
#define Main gStatusScreenBgFlag
#define Seq_ctr gSeqCounter
#define Select_pl_init D_801C2B80
#define pBgm gBgmCtrl
#define SELECT_HEAP_BASE 0x80100000
#define SELECT_FLG_LOCK_CURSOR0 2
#define SELECT_FLG_LOCK_CURSOR3 4
#define BGM_NONE 0xFF
#define BGM_MAIN 0
#define BGM_START 1
#define CORE_VB_READ 4
#define BG_MODE_CLEAR 2
#define BG_MODE_ROOM 0
#define BG_MODE_NONE 0
#define BGM_OP_SFT 24
#define BGM_CH_SFT 28
#define BGM_CTR(ch, op) (((ch) << BGM_CH_SFT) | ((op) << BGM_OP_SFT))
#define SndBgmCtr(ch, op) bgmControl(BGM_CTR(ch, op))
#define SetBgm(bgm, main, sub) (*(USHORT *)(bgm) = (USHORT)(((sub) << 8) | (main)))
#define EM_BE_ENABLED 1

void taskSuspend(s32);
void bgSetMode(s32, s32);
void stopAllSeqAndCloseVabs(void);
void loadMainBgm(void);
void bgmControl(s32);
void loadSeCoreVab(s32, s32);
void loadSelectScreenTexture(void);
void initSelectScreenSprites(void);
void initSelectCameraParams(void);
void resetEnemyPartsState(ENEMY_WORK *);
UCHAR *loadSelectModel(ENEMY_WORK *, UCHAR *, UCHAR, UCHAR);
void initSelectMotion(ENEMY_WORK *, s32);
void initSelectEntryFromMotion(ENEMY_WORK *);
void fadeSet(s32, s32, s32, s32);

/**
 * Initialises the select screen: stops the current task, resets background and sound, loads the shared
 * select resources, and builds the four enemy works and their sprites from the select heap. Finally
 * locks cursor entries according to the saved Ex-open level and fades the screen in.
 */
VOID initSelectScreen(VOID)
{
    BGMCTR bgm;
    UCHAR* pFree;
    ENEMY_WORK* pEmTop;
    ULONG k;
    register ULONG Size;
    register GLOBAL_FULL* pG;
    register SELECT* pWk;

    pWk = &Select_wk;
    taskSuspend(0);
    Main.Vloop = 2;

    Select_wk.pHeap = (UCHAR *)SELECT_HEAP_BASE;
    bgSetMode(BG_MODE_CLEAR, 0);
    stopAllSeqAndCloseVabs();

    pG = &G;
    pFree = pG->pFree_work;
    SetBgm(&bgm, 0x39, BGM_NONE);
    pBgm = (UCHAR *)&bgm;
    Seq_ctr[0].Ctrl = 0;
    Seq_ctr[0].Vol_l = 100;
    Seq_ctr[0].Vol_r = 100;
    pG->pFree_work = Select_wk.pHeap;
    loadMainBgm();
    pG->pFree_work = pFree;

    SndBgmCtr(BGM_MAIN, BGM_START);
    loadSeCoreVab(0x15, CORE_VB_READ);
    loadSelectScreenTexture();
    Main.Scrl_type = 1;
    initSelectScreenSprites();

    pG = &G;
    Size = sizeof(ENEMY_WORK);
    pEmTop = (ENEMY_WORK *)Select_wk.pHeap;
    Select_wk.pHeap += Size * 4;
    for (k = 0; k < 4; k++)
    {
        pG->pEnemy[k] = pEmTop;
        pEmTop->Be_flg = EM_BE_ENABLED;
        pEmTop = (ENEMY_WORK *)((UCHAR *)pEmTop + Size);
        pG->pEnemy[k]->Id = Select_pl_init[k].Id;
    }

    for (k = 0; k < 4; k++)
    {
        pWk->Cursor_no = k;
        pWk->pHeap = loadSelectModel(pG->pEnemy[k], pWk->pHeap, 5 + k * 2, k * 2);
    }

    Select_wk.pHeap = (UCHAR *)(Select_wk.pMoji = (void *)Select_wk.pHeap) + 0x20C0;

    for (k = 0; k < 4; k++)
    {
        initSelectMotion(pG->pEnemy[k], k);
        initSelectEntryFromMotion(pG->pEnemy[k]);
    }

    initSelectCameraParams();

    pWk->Cursor_no = 1;
    pWk->Blink_cnt = 0;
    pWk->Blink_dir = 0;
    pWk->Flg = 0;
    switch (G.SaveData.Ex_open_level)
    {
    case 0:
        pWk->Flg = SELECT_FLG_LOCK_CURSOR0 | SELECT_FLG_LOCK_CURSOR3;
        resetEnemyPartsState(G.pEnemy[0]);
        resetEnemyPartsState(G.pEnemy[3]);
        break;
    case 1:
        pWk->Flg = SELECT_FLG_LOCK_CURSOR3;
        resetEnemyPartsState(G.pEnemy[3]);
        break;
    }

    fadeSet(0x200, -3072, 7, 1);
    bgSetMode(BG_MODE_ROOM, 0);
    pWk->Main_rtn = 1;
}
