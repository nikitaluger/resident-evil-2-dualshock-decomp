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
    ROOM_WORK *gCurrentRoom;
    UCHAR *pFree_work_head;
    UCHAR *pFree_work;
    UCHAR pad3[0x23F8 - 0x2148];
    UCHAR Cbuf_id;
    UCHAR pad4[0x398C - 0x23F9];
    ULONG System_flg;
    UCHAR pad5[0x39B0 - 0x3990];
    UCHAR Result_on;
} GLOBAL_MIN;

extern GLOBAL_MIN gGame;
extern TitleWork gTitleWork;
extern ROOM_WORK D_80196F0C;
extern void (*gTitleRoutines[])(void);
extern UCHAR gDieDemoNameMode12[];

#define G gGame
#define Ti gTitleWork
#define Ex_room_work D_80196F0C
#define TitlePrim (Ti.prim)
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

void setPadRepeat(ULONG, SHORT);
void loadTitleMojiBackground(void);
ULONG CdRead(ULONG, ULONG*, ULONG, UCHAR*);
void TaskSleep(SHORT);
void loadCoreSoundVab(UCHAR, UCHAR);
void Snd_sys_room_set(void);
void initTitleSprites(void);

/**
 * Title-screen entry point. Resets the pad state, points the title sprite
 * buffer at its work area and initializes the title sprites. When the result
 * screen is enabled it also loads the core sound bank, reads the room-800
 * sound data into the title sound buffer, sets up the room work and starts the
 * sound system. It then dispatches the current title main routine forever.
 */
VOID titleMain(VOID)
{
    ULONG read_size;

    setPadRepeat(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 0x60A);
    Ti.mainRoutine = TI_RTN_LOGO;
    TitlePrim = TITLE_PRIM_BUF;
    initTitleSprites();
    if (G.Result_on != 0)
    {
        Ti.mainRoutine = TI_RTN_RESULT;
        loadCoreSoundVab(0x11, 0);
        G.pFree_work = TITLE_ROOM_SND_BUF;
        do
        {
            read_size = CdRead(ROOM800_SND, (ULONG*)G.pFree_work, CD_READ_TASK, gDieDemoNameMode12);
        } while (read_size == 0xFFFFFFFF);
        Ex_room_work.Reverb_lv = 0;
        Ex_room_work.pEdt0 = (ULONG*)TITLE_ROOM_SND_BUF;
        Ex_room_work.pVh0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xC0);
        Ex_room_work.pVb0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xCE0);
        G.pFree_work += read_size;
        G.gCurrentRoom = &Ex_room_work;
        Snd_sys_room_set();
        loadTitleMojiBackground();
    }
    do
    {
        gTitleRoutines[Ti.mainRoutine]();
        TaskSleep(1);
    } while (1);
}
