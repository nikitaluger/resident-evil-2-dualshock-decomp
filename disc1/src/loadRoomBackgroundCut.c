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

typedef struct SAVE_DATA
{
    UCHAR pad[0x234];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT gCutNo;
    SHORT Room_no_old;
    SHORT Cut_no_old;
} SAVE_DATA;

typedef struct RCUT
{
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;

typedef struct VCUT { UCHAR pad[16]; } VCUT;

typedef struct ROOM_WORK
{
    UCHAR nSprite, nCut, nOmodel, nItem, nDoor, nRoom_at, Reverb_lv, nSprite_max;
    ULONG* pEdt0;
    ULONG* pVh0;
    ULONG* pVb0;
    ULONG padd0;
    ULONG padd1;
    ULONG* pRbj_end;
    ULONG* pSca;
    RCUT* pRcut;
    VCUT* pVcut;
} ROOM_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* gCurrentRoom;
    UCHAR pad1[0x2150 - 0x2140];
    VCUT* Cccut;
    UCHAR pad2[0x2358 - 0x2154];
    UCHAR* pBs_check_sum;
    UCHAR pad3[0x3900 - 0x235C];
    USHORT* pBs_size;
    UCHAR pad4[0x398C - 0x3904];
    ULONG System_flg;
    UCHAR pad5[0x3A08 - 0x3990];
    UCHAR Ctpage;
    UCHAR Cclut;
    UCHAR Next_cut_no;
    UCHAR pad6[0x8400 - 0x3A0B];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct fpos
{
    ULONG size;
    USHORT sector;
    UCHAR sec_high;
    UCHAR sum;
} fpos;

typedef struct CD
{
    UCHAR Cd_rtn_no;
    UCHAR Xa_rtn_no;
    UCHAR Check_sum_flg;
    UCHAR Type;
    ULONG Fpos;
    ULONG Fsize;
    ULONG Fsize_now;
    ULONG Fsize_read;
    ULONG Fsector;
    USHORT Fsector_num;
    USHORT Fsector_read;
    USHORT Fno;
    UCHAR Fsum;
    UCHAR Sum;
} CD;

extern MAIN gBgWork;
#define Main gBgWork
extern GLOBAL gGame;
#define G gGame
extern CD gCdWork;
#define Cd gCdWork
extern fpos gCdFileInfoTable[];
#define floc gCdFileInfoTable
extern ULONG* Rdt_tbl[7];
#define Rdt_tbl Rdt_tbl
extern UCHAR gPadActuatorLevel[];
#define Act_mtr_lv gPadActuatorLevel

#define SCREEN_X 320
#define SCREEN_Y 240
#define CUT_MAX 16
#define BG_SECTOR_SIZE 32
#define CD_SUM_CHECK 0
#define CD_SUM_CHECK_BS 2
#define BG_CHG_REDRAW 2
#define SYS_PSP_OFF (1UL << 20)
#define SYS_BS_READ_SKIP (1UL << 29)
#define RDT_BSS_OFS 0x23A
#define BG_BS_BUF ((ULONG*)0x80190000)
#define BG_TIM_BUF ((ULONG*)0x801A5800)
#define BG_DCT_IN_BUF ((ULONG*)0x80199E00)
#define BG_IMG_BUF ((ULONG*)0x80198000)
#define SCRATCHPAD ((ULONG*)0x1F800000)
#define CD_READ_PRE_VSYNC 2
#define FOCAL_PIXELS(v) ((v) >> 7)
#define SysFlag(mask) (G.System_flg & (mask))
#define CTPAGE(g) (*(USHORT*)&(g).Ctpage)
#define CLUT_PAGE(tpage, clut) ((tpage) | ((clut) << 8))
#define SetTexturePage(tpage, clut) (CTPAGE(G) = CLUT_PAGE(tpage, clut))
#define RoomFile(stage, room) (((SHORT*)Rdt_tbl[stage])[room])
#define ChecksumBS(room, cut) (((UCHAR (*)[CUT_MAX])G.pBs_check_sum)[room][cut])
#define DiscLBA0(f) (((f).sec_high << 16) + (f).sector)

VCUT* getRoomCut(ULONG Fc);
VOID setupCutSprites(VOID);
VOID func_80010000(ULONG* pBuf);
INT func_80010084(VOID);
VOID copyMem16(ULONG* dest, ULONG* source, INT size);
ULONG CdRead(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);
VOID Mapping_tim(ULONG* pTim_Adr);
VOID setLookAtViewMatrix(LONG* pVp, LONG* pVr);
VOID setGeomScreen(LONG z);
VOID mdecInit(LONG mode);
VOID dsSetIntrFlag1(CODE_PTR cb);
VOID func_80095004(ULONG* src, ULONG* dst);
VOID setupMdecQuantTable(ULONG* src, LONG mode);
VOID mdecStartOutDmaWrapper(ULONG* dest, LONG size);
LONG mdecOutSync(LONG mode);
LONG LoadImage(RECT* rect, ULONG* p);
LONG storeImageRect(RECT* rect, ULONG* p);

/**
 * Loads the background for the current room camera cut: reads BS data from CD when needed, decodes any
 * embedded TIM texture, streams MDEC image strips into VRAM, then applies the cut's projection and
 * camera view.
 */
VOID loadRoomBackgroundCut(VOID)
{
    static RECT Rect = { 0, 0, 16, SCREEN_Y };
    register GLOBAL* pG = &G;
    register LONG i;
    register UCHAR* pBuf;
    register USHORT (*pBsize)[CUT_MAX];
    UCHAR Act[2];

    Act[0] = Act_mtr_lv[0];
    Act[1] = Act_mtr_lv[1];
    Act_mtr_lv[1] = 0;
    Act_mtr_lv[0] = 0;
    if (Main.Bg_chg_flg == BG_CHG_REDRAW)
    {
        goto redraw;
    }

    pG->SaveData.Cut_no_old = pG->SaveData.gCutNo;
    pG->SaveData.gCutNo = pG->Next_cut_no;
    pG->Cccut = getRoomCut(pG->SaveData.gCutNo);

    do
    {
    } while (0);

    if (!SysFlag(SYS_PSP_OFF))
    {
        setupCutSprites();
    }

    pBsize = (USHORT (*)[CUT_MAX])pG->pBs_size;

    if (SysFlag(SYS_BS_READ_SKIP))
    {
        G.System_flg &= ~SYS_BS_READ_SKIP;
        goto tim_desld;
    }

    Cd.Check_sum_flg = CD_SUM_CHECK_BS;
    Cd.Fsize = pBsize[pG->SaveData.Room_no][pG->SaveData.gCutNo];
    Cd.Fno = RoomFile(pG->SaveData.Stage_no, pG->SaveData.Room_no) - RDT_BSS_OFS;
    Cd.Fsum = ChecksumBS(pG->SaveData.Room_no, pG->SaveData.gCutNo);
    Cd.Fsector = DiscLBA0(floc[Cd.Fno]) + pG->SaveData.gCutNo * BG_SECTOR_SIZE;
    CdRead(Cd.Fno, (ULONG*)BG_BS_BUF, CD_READ_PRE_VSYNC, (UCHAR*)"BS");
    Cd.Check_sum_flg = CD_SUM_CHECK;
tim_desld:
    if (*(ULONG*)((UCHAR*)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.gCutNo] - 4))
    {
        func_80010000((ULONG*)BG_TIM_BUF);
        i = *(ULONG*)((UCHAR*)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.gCutNo] - 8);
        pBuf = (UCHAR*)i;
        do
        {
            copyMem16((ULONG*)SCRATCHPAD, (ULONG*)(pBuf + (ULONG)BG_BS_BUF), 1024);
            pBuf += 0x400;
        } while (!func_80010084());
        {
            register USHORT Tpage_clut = CTPAGE(*pG);

            SetTexturePage(21, 0);
            Mapping_tim((ULONG*)BG_TIM_BUF);
            CTPAGE(*pG) = Tpage_clut;
        }
    }
redraw:
    Rect.x = 0;
    Rect.y = Main.Rect.y = Main.pDb->Draw.ofs[1];

    mdecInit(0);
    dsSetIntrFlag1(0);
    func_80095004((ULONG*)BG_BS_BUF, (ULONG*)BG_DCT_IN_BUF);
    setupMdecQuantTable((ULONG*)BG_DCT_IN_BUF, 0);

    for (i = 0; i < SCREEN_X; i += 16)
    {
        mdecStartOutDmaWrapper((ULONG*)BG_IMG_BUF, 16 * SCREEN_Y / 2);
        mdecOutSync(0);
        LoadImage(&Rect, (ULONG*)BG_IMG_BUF);
        Rect.x += 16;
    }

    storeImageRect((RECT*)&Main.Rect, (ULONG*)BG_IMG_BUF);
    setGeomScreen(FOCAL_PIXELS(pG->gCurrentRoom->pRcut[pG->SaveData.gCutNo].ViewR));
    setLookAtViewMatrix(pG->gCurrentRoom->pRcut[pG->SaveData.gCutNo].View_p, pG->gCurrentRoom->pRcut[pG->SaveData.gCutNo].View_r);
    Act_mtr_lv[0] = Act[0];
    Act_mtr_lv[1] = Act[1];
}
