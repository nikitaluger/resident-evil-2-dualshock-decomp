/* identical to func_80032984 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR pad0[0x398C];
    ULONG System_flg;
    UCHAR pad1[0x8050 - 0x3990];
    USHORT Movie_Isrgb24;
} GLOBAL;
typedef struct VM_WORK
{
    ULONG* Rl_buff[2];
    ULONG* pImage_buff;
    USHORT End_frame;
    USHORT Movie_volume;
    UCHAR Rno;
    UCHAR Cbuf_id;
    USHORT Movie_w;
    UCHAR Movie_sync;
    UCHAR Status;
    UCHAR Eom;
    UCHAR Free0;
    USHORT Frame;
    USHORT Volume;
    ULONG Start_sector;
    USHORT Movie_cancel;
} VM_WORK;
typedef struct VM_DISP
{
    RECT Rect;
    TILE Cinesco[2][2];
    ULONG Cine_switch;
    USHORT Pos_x;
    USHORT Cur_pos_x;
    USHORT Pos_y;
    USHORT Width;
    USHORT Size;
    USHORT Count;
    USHORT Loop;
    USHORT Attribute;
    USHORT Isrgb24;
} VM_DISP;

extern MAIN dispEnvTable;
#define Main dispEnvTable
extern GLOBAL gGpuWork;
#define G gGpuWork
extern VM_WORK gMovieWork;
#define Vm_work gMovieWork
extern VM_DISP gDrawParams;
#define Vm_disp gDrawParams
extern RECT D_80010AF0;

#define SCREEN_X 320
#define SCREEN_X_RGB24 384
#define MOVIE_SAVE_W (SCREEN_X_RGB24 - SCREEN_X)
#define MOVIE_ATTR_BG_OFF 0x1
#define MOVIE_ATTR_OVER_GAME 0x8
#define MOVIE_ATTR_END_BLACK 0x40
#define MOVIE_ATTR_END_WHITE 0x80
#define MOVIE_RGB16 0
#define BG_MODE_ROOM 0
#define BG_MODE_CLEAR 2
#define BG_CHG_REDRAW 2
#define SYS_MOVIE_UPDATE (1UL << 15)
#define BgSetMode(mode, r, g, b) bgSetMode((mode), ((r) | ((g) << 8) | ((b) << 16)))
#define Close_movie closeMoviePlayback

extern VOID closeMoviePlayback(VOID);
extern VOID bgSetMode(ULONG, ULONG);

/**
 * Ends movie playback: closes the movie stream, then restores the background according to the movie
 * attributes (room background, black/white fade, or redraw) and clears the RGB24/movie-width state so
 * the next frame or movie starts in 16-bit mode.
 */
VOID finishMoviePlayback(VOID)
{
    register VM_WORK* pVm_work = &Vm_work;
    register VM_DISP* pVm_disp = &Vm_disp;
    RECT unusedRect;

    unusedRect = D_80010AF0;
    (VOID)unusedRect;
    Close_movie();
    if (pVm_disp->Attribute & MOVIE_ATTR_BG_OFF)
    {
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_END_BLACK)
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_END_WHITE)
    {
        BgSetMode(BG_MODE_CLEAR, 255, 255, 255);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_OVER_GAME)
    {
        if (pVm_disp->Isrgb24 == MOVIE_RGB16)
        {
            BgSetMode(BG_MODE_ROOM, 0, 0, 0);
            Main.Bg_chg_flg = BG_CHG_REDRAW;
        }
        else
        {
            G.Movie_Isrgb24 = MOVIE_RGB16;
            pVm_work->Movie_w = SCREEN_X;
        }
    }
    else
    {
        G.System_flg |= SYS_MOVIE_UPDATE;
        G.Movie_Isrgb24 = MOVIE_RGB16;
        pVm_work->Movie_w = SCREEN_X;
    }
}
