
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
    SHORT gCutNo;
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
    ROOM_WORK_PART* gCurrentRoom;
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
extern MAIN gBgWork;
#define Main gBgWork
extern GLOBAL gGame;
#define G gGame
extern LONG gScrollHeight;
#define Scrl_h gScrollHeight
extern LONG gScrlOfsY;
#define Scrl_ofs_y gScrlOfsY
typedef struct { SHORT y; SHORT w; SHORT h; } RECT_TAIL;
extern RECT_TAIL gBgLoadRectTail;
#define Rect_y gBgLoadRectTail.y
#define Rect_h gBgLoadRectTail.h
#define Rect_addr ((RECT*)((SHORT*)&gBgLoadRectTail - 1))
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
VOID DrawSync(LONG arg);

VOID updateSeRequests(VOID);
VOID sendDrawEnvPacket(DRAWENV* env);
VOID PutDispEnv(DISPENV* env);
VOID updateMoviePlayback(VOID);
VOID loadRoomBackgroundCut(VOID);
VOID* setDefDrawEnv(DRAWENV* env, SHORT x, SHORT y, SHORT w, SHORT h);
VOID* setDispEnv(DISPENV* env, SHORT x, SHORT y, SHORT w, SHORT h);
LONG LoadImage(RECT* rect, ULONG* p);
VOID debugDrawOTag(ULONG* ot);
VOID initSprtFlatPrim(TILE* tile);
VOID addPrimToList(ULONG* ot, VOID* prim);
/**
 * Synchronizes the frame, applies draw/display environments, handles room background cut changes and
 * scroll blits, submits ordering tables, and swaps the active GPU buffer.
 */
VOID drawBackgroundAndSwapBuffers(VOID)
{
    register MAIN* pMain = &Main;          // alias of Main
    register GLOBAL* pG = &G;              // alias of G

    DrawSync(0);
    vsyncService(Main.Vloop);
    updateSeRequests();
    sendDrawEnvPacket((DRAWENV*)&Main.pDb->Draw);
    PutDispEnv((DISPENV*)&Main.pDb->Disp);
    if (!StatFlag(STAT_BG_HOLD) && G.SaveData.gCutNo != G.Next_cut_no)
    {
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;
    }
    if (SysFlag(SYS_MOVIE))
    {
        updateMoviePlayback();
    }
    if (pMain->Bg_mode == BG_MODE_ROOM)
    {
        if (pMain->Bg_chg_flg != BG_CHG_NONE)
        {
            loadRoomBackgroundCut();
            G.Status_flg |= STAT_CAM_CHANGE;
            if (!pMain->Db[0].Draw.ofs[1])
            {
                setDefDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                setDefDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, 0, SCREEN_X, SCREEN_Y);
                setDispEnv((DISPENV*)&pMain->Db[0].Disp, 0, 0, SCREEN_X, SCREEN_Y);
                setDispEnv((DISPENV*)&pMain->Db[1].Disp, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
            }
            else
            {
                setDefDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, 0, SCREEN_X, SCREEN_Y);
                setDefDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                setDispEnv((DISPENV*)&pMain->Db[0].Disp, 0, SCREEN_Y, SCREEN_X, SCREEN_Y);
                setDispEnv((DISPENV*)&pMain->Db[1].Disp, 0, 0, SCREEN_X, SCREEN_Y);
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
            register ULONG* pAdr;  // buffer for the rows from Scrl_y down
            register ULONG* pAdr2; // buffer whose last Scrl_y rows go on top (G.Scrl_flg bit 0 swaps them)

            if (pG->Scrl_flg & 1)
            {
                pAdr = pG->gCurrentRoom->pScrl;
                pAdr2 = SCRL_BUF;
            }
            else
            {
                pAdr = SCRL_BUF;
                pAdr2 = pG->gCurrentRoom->pScrl;
            }
            if (pMain->Scrl_type)
            {
                pAdr += 5;
            }
            if (Scrl_ofs_y)
            {
                Rect_y = pMain->pDb->Draw.ofs[1];
                Rect_h = Scrl_ofs_y;
                LoadImage(Rect_addr, pAdr);
            }
            Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y;
            Rect_h = pG->Scrl_y;
            LoadImage(Rect_addr, pAdr2 + (Scrl_ofs_y + Scrl_h - pG->Scrl_y) * ASPECT_X);
            Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + pG->Scrl_y;
            Rect_h = Scrl_h - pG->Scrl_y;
            LoadImage(Rect_addr, pAdr + Scrl_ofs_y * ASPECT_X);
            if (Scrl_h != SCREEN_Y)
            {
                Rect_y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + Scrl_h;
                Rect_h = SCREEN_Y - (Scrl_ofs_y + Scrl_h);
                LoadImage(Rect_addr, pAdr + (Scrl_ofs_y + Scrl_h) * ASPECT_X);
            }
        }
    }
    if (pMain->Bg_mode == BG_MODE_CLEAR)
    {
        initSprtFlatPrim((TILE*)&pMain->pDb->Bg_clr);
        addPrimToList(pG->pOt2 + OT2_BACK, &pMain->pDb->Bg_clr);
    }
movie_draw:
    debugDrawOTag(pG->pOt2 + OT2_BACK);
    debugDrawOTag(pG->pOt1 + OT1_BACK);
    debugDrawOTag(pG->pOt0 + OT0_BACK);
no_draw:
    pG->Cbuf_id ^= 1;
    if (!SysFlag(SYS_MOVIE))
    {
        pMain->Bg_chg_flg = BG_CHG_NONE;
    }
}
