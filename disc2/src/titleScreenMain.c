/* identical to func_80191808 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR Sub_rtn3;
    UCHAR Stereo_bak;
    UCHAR Sel_mode;
    UCHAR Cur;
    UCHAR Disp_cnt;
    SCHAR Disp_add;
    UCHAR Moji_move_cnt;
    UCHAR Moji_kido;
    UCHAR Moji_kido2;
    UCHAR Rookie_cnt;
    UCHAR Rookie_flg;
    UCHAR Pad_0F;
    USHORT Timer;
    SHORT Kido;
    SHORT Add;
    SHORT Tile_kido;
    SHORT Bg_y;
    SHORT Pad_1A;
    LONG Bg_cnt;
    UCHAR Moji0[0xC];
    UCHAR Moji1[0xC];
    SPRT2* Prim;
    SHORT Fade_val;
    SHORT Fade_add;
    SHORT Fade_val2;
    UCHAR Ex_rtn;
    UCHAR Ex_cur;
} TITLE_WORK;

typedef struct {
    UCHAR nSprite;
    UCHAR nCut;
    UCHAR nOmodel;
    UCHAR nItem;
    UCHAR nDoor;
    UCHAR nRoom_at;
    UCHAR Reverb_lv;
    UCHAR nSprite_max;
    ULONG *pEdt0;
    ULONG *pVh0;
    ULONG *pVb0;
} ROOM_WORK;

typedef struct {
    UCHAR pad0[0x40];
    ULONG *pOt0;
    UCHAR pad1[0x2044 - 0x44];
    ULONG *pOt1;
    UCHAR pad2[0x213C - 0x2048];
    ROOM_WORK *pRoom;
    UCHAR *pFree_work_head;
    UCHAR *pFree_work;
    UCHAR pad3[0x23F8 - 0x2148];
    UCHAR Cbuf_id;
    UCHAR pad4[0x398C - 0x23F9];
    ULONG System_flg;
    UCHAR pad5[0x39B0 - 0x3990];
    UCHAR Result_on;
} GLOBAL_MIN;

extern GLOBAL_MIN gGpuWork;
extern TITLE_WORK titleWork;
extern ROOM_WORK D_80196F24;
extern void (*D_80196E58[])(void);
extern UCHAR diedemoFile0C[];

#define G gGpuWork
#define Ti titleWork
#define Ex_room_work D_80196F24
#define TitlePrim (Ti.Prim)
#define TI_RTN_LOGO 0
#define TI_RTN_RESULT 7
#define TITLE_PRIM_BUF ((SPRT2*)0x8018F040)
#define TITLE_ROOM_SND_BUF ((UCHAR*)0x80168000)
#define ROOM800_SND 0x19C
#define CD_READ_TASK 1
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000

void setPadState(ULONG, SHORT);
void loadTitleScreenAssets(void);
ULONG cdReadSectors(ULONG, ULONG*, ULONG, UCHAR*);
void taskSleep(SHORT);
void loadSeCoreVab(UCHAR, UCHAR);
void loadRoomVab(void);
void initTitleLogoPrim(void);

/** Title-screen main task. Puts the pad into all-directions state, selects the
 * logo main routine and builds its primitives. When a title result is pending
 * it loads the core and room VAB into the sound buffer, sets up the room work
 * from that buffer and loads the room VAB, then enters the current title main
 * routine once per frame forever. */
VOID titleScreenMain(VOID)
{
    ULONG cdSize;

    setPadState(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 0x60A);
    Ti.Main_rtn = TI_RTN_LOGO;
    TitlePrim = TITLE_PRIM_BUF;
    initTitleLogoPrim();
    if (G.Result_on != 0)
    {
        Ti.Main_rtn = TI_RTN_RESULT;
        loadSeCoreVab(0x11, 0);
        G.pFree_work = TITLE_ROOM_SND_BUF;
        do
        {
            cdSize = cdReadSectors(ROOM800_SND, (ULONG*)G.pFree_work, CD_READ_TASK, diedemoFile0C);
        } while (cdSize == 0xFFFFFFFF);
        Ex_room_work.Reverb_lv = 0;
        Ex_room_work.pEdt0 = (ULONG*)TITLE_ROOM_SND_BUF;
        Ex_room_work.pVh0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xC0);
        Ex_room_work.pVb0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xCE0);
        G.pFree_work += cdSize;
        G.pRoom = &Ex_room_work;
        loadRoomVab();
        loadTitleScreenAssets();
    }
    do
    {
        D_80196E58[Ti.Main_rtn]();
        taskSleep(1);
    } while (1);
}
