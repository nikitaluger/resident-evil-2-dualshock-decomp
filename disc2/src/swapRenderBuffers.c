/* identical to swapRenderBuffers in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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
typedef void (*CODE_PTR)();
typedef struct { SHORT x, y, w, h; } RECT;
typedef struct DRAWENV
{
    UCHAR pad0[8];
    SHORT ofs[2];
    UCHAR padC[0xA];
    UCHAR dtd;
    UCHAR dfe;
    UCHAR pad18[0x5C - 0x18];
} DRAWENV;
typedef struct DISPENV { UCHAR pad[0x14]; } DISPENV;
typedef struct DR_MODE { ULONG tag; ULONG code[2]; } DR_MODE;
typedef struct TILE
{
    ULONG tag;
    UCHAR r0, g0, b0, code;
    SHORT x0, y0, w, h;
} TILE;
typedef struct DBUF
{
    DRAWENV Draw;
    DISPENV Disp;
    DR_MODE Curtain_Dm;
    DR_MODE Pause_Dm;
    TILE Bg_clr;
} DBUF;
typedef struct FADE { UCHAR pad[0x4C]; } FADE;
typedef struct MAIN
{
    DBUF Db[2];
    DBUF* pDb;
    ULONG Pad_rmask;
    UCHAR Pad_wait_time;
    UCHAR Pad_repeat_time;
    UCHAR Vloop;
    UCHAR Bg_chg_flg;
    FADE Fade[4];
    RECT Rect;
    UCHAR Bg_mode;
    UCHAR Curtain_kido;
    UCHAR Key_idx;
    UCHAR Scrl_type;
    UCHAR Padoff_stop_flg[4][2];
    UCHAR Pollhost_flg;
} MAIN;
typedef struct SAVE_DATA_PART
{
    UCHAR pad[0x238];
    SHORT Cut_no;
} SAVE_DATA_PART;
typedef struct ROOM_WORK_PART
{
    UCHAR pad0[0x44];
    ULONG* pScrl;
} ROOM_WORK_PART;
typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    ULONG* pOt0;
    ULONG Ot1[2][1024];
    ULONG* pOt1;
    ULONG Ot2[2][16];
    ULONG* pOt2;
    UCHAR pad20CC[0x213C - 0x20CC];
    ROOM_WORK_PART* pRoom;
    UCHAR pad2140[0x23F8 - 0x2140];
    UCHAR Cbuf_id;
    UCHAR pad23F9[0x398C - 0x23F9];
    ULONG System_flg;
    UCHAR pad3990[0x39F0 - 0x3990];
    ULONG Status_flg;
    UCHAR pad39F4[0x3A0A - 0x39F4];
    UCHAR Next_cut_no;
    UCHAR pad3A0B[0x82AC - 0x3A0B];
    SHORT Scrl_y;
    SHORT Scrl_flg;
    UCHAR pad82B0[0x8400 - 0x82B0];
    SAVE_DATA_PART SaveData;
} GLOBAL;
extern MAIN dispEnvTable;
#define Main dispEnvTable
extern GLOBAL gGpuWork;
#define G gGpuWork
extern LONG D_8009DBC8;
#define Scrl_h D_8009DBC8
extern LONG D_8009DBCC;
#define Scrl_ofs_y D_8009DBCC
typedef struct { SHORT y; SHORT w; SHORT h; } RECT_TAIL;
extern RECT_TAIL D_8009DBD2;
#define Rect_y D_8009DBD2.y
#define Rect_h D_8009DBD2.h
#define Rect_addr ((RECT*)((SHORT*)&D_8009DBD2 - 1))
#define SCREEN_X 320
#define SCREEN_Y 240
#define ASPECT_X (SCREEN_X / 2)
#define OT0_LEN 8
#define OT1_LEN 1024
#define OT2_LEN 16
#define OT0_BACK (OT0_LEN - 1)
#define OT1_BACK (OT1_LEN - 1)
#define OT2_BACK (OT2_LEN - 1)
#define BG_MODE_ROOM 0
#define BG_MODE_CLEAR 2
#define BG_CHG_NONE 0
#define BG_CHG_NEW_CUT 1
#define STAT_BG_HOLD (1UL << 7)
#define STAT_CAM_CHANGE (1UL << 20)
#define SYS_MOVIE (1UL << 9)
#define StatFlag(mask) (G.Status_flg & (mask))
#define SysFlag(mask) (G.System_flg & (mask))
#define SCRL_BUF ((ULONG*)0x80198000)
VOID prepareSpritePrimitive(LONG arg);

VOID updateSeRequests(VOID);
VOID submitSpritePacket(DRAWENV* env);
VOID putDispEnv(DISPENV* env);
VOID updateMovieStateMachine(VOID);
VOID bgUpdate(VOID);
VOID* initDrawEnv(DRAWENV* env, SHORT x, SHORT y, SHORT w, SHORT h);
VOID* func_8008F768(DISPENV* env, SHORT x, SHORT y, SHORT w, SHORT h);
LONG setupGpuPrimitive(RECT* rect, ULONG* p);
VOID func_80090958(ULONG* ot);
VOID setTile(TILE* tile);
VOID addPrimitive(ULONG* ot, VOID* prim);
/**
 * Prepares and swaps the active draw/display buffers for the next frame.
 * Handles room background cut changes, scroll-region image uploads, optional clear background, and OT submission.
 */
VOID swapRenderBuffers(VOID)
{
    register MAIN* pMain = &Main;          // alias of Main
    register GLOBAL* pG = &G;              // alias of G

    prepareSpritePrimitive(0);
    vblankTimer(Main.Vloop);
    updateSeRequests();
    submitSpritePacket((DRAWENV*)&Main.pDb->Draw);
    putDispEnv((DISPENV*)&Main.pDb->Disp);
    if (!StatFlag(STAT_BG_HOLD) && G.SaveData.Cut_no != G.Next_cut_no)
    {
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    }
    if (SysFlag(SYS_MOVIE))
    {
        updateMovieStateMachine();
    }
    if (pMain->Bg_mode == BG_MODE_ROOM)
    {
        if (pMain->Bg_chg_flg != BG_CHG_NONE)
        {
            bgUpdate();
            G.Status_flg |= STAT_CAM_CHANGE;
            if (!pMain->Db[0].Draw.ofs[1])
            {
                initDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                initDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, 0, SCREEN_X, SCREEN_Y);
                func_8008F768((DISPENV*)&pMain->Db[0].Disp, 0, 0, SCREEN_X, SCREEN_Y);
                func_8008F768((DISPENV*)&pMain->Db[1].Disp, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
            }
            else
            {
                initDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, 0, SCREEN_X, SCREEN_Y);
                initDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                func_8008F768((DISPENV*)&pMain->Db[0].Disp, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                func_8008F768((DISPENV*)&pMain->Db[1].Disp, 0, 0, SCREEN_X, SCREEN_Y);
            }
            pMain->Db[0].Draw.dfe = pMain->Db[1].Draw.dfe = 1;
            pMain->Db[0].Draw.dtd = pMain->Db[1].Draw.dtd = 0;
#ifdef REGION_PAL
            pMain->Db[0].Disp.screen.y = PAL_SCREEN_Y;
            pMain->Db[1].Disp.screen.y = PAL_SCREEN_Y;
#endif
            if (SysFlag(SYS_MOVIE))
            {
                goto movie_draw;
            }
            goto no_draw;
        }
        {
            register ULONG* scrollBase;  // buffer for the rows from Scrl_y down
            register ULONG* scrollTop; // buffer whose last Scrl_y rows go on top (G.Scrl_flg bit 0 swaps them)

            if (pG->Scrl_flg & 1)
            {
                scrollBase = pG->pRoom->pScrl;
                scrollTop = SCRL_BUF;
            }
            else
            {
                scrollBase = SCRL_BUF;
                scrollTop = pG->pRoom->pScrl;
            }
            if (pMain->Scrl_type)
            {
                scrollBase += 5;
            }
            if (Scrl_ofs_y)
            {
                Rect_y = pMain->pDb->Draw.ofs[1];
                Rect_h = Scrl_ofs_y;
                setupGpuPrimitive(Rect_addr, scrollBase);
            }
            Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y;
            Rect_h = pG->Scrl_y;
            setupGpuPrimitive(Rect_addr, scrollTop + (Scrl_ofs_y + Scrl_h - pG->Scrl_y) * ASPECT_X);
            Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + pG->Scrl_y;
            Rect_h = Scrl_h - pG->Scrl_y;
            setupGpuPrimitive(Rect_addr, scrollBase + Scrl_ofs_y * ASPECT_X);
            if (Scrl_h != SCREEN_Y)
            {
                Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + Scrl_h;
                Rect_h = SCREEN_Y - (Scrl_ofs_y + Scrl_h);
                setupGpuPrimitive(Rect_addr, scrollBase + (Scrl_ofs_y + Scrl_h) * ASPECT_X);
            }
        }
    }
    if (pMain->Bg_mode == BG_MODE_CLEAR)
    {
        setTile((TILE*)&pMain->pDb->Bg_clr);
        addPrimitive(pG->pOt2 + OT2_BACK, &pMain->pDb->Bg_clr);
    }
movie_draw:
    func_80090958(pG->pOt2 + OT2_BACK);
    func_80090958(pG->pOt1 + OT1_BACK);
    func_80090958(pG->pOt0 + OT0_BACK);
no_draw:
    pG->Cbuf_id ^= 1;
    if (!SysFlag(SYS_MOVIE))
    {
        pMain->Bg_chg_flg = BG_CHG_NONE;
    }
}
