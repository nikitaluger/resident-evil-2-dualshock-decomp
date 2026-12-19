typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 w;
    u16 h;
} SPRT;

typedef struct {
    u8 Main_rtn;
    u8 Sub_rtn0;
    u8 Sub_rtn1;
    u8 Sub_rtn2;
    u8 Sub_rtn3;
    u8 Sub_rtn4;
    u8 Sub_rtn5;
    u8 Sub_rtn6;
    u8 pad8[9];
    s8 F_sel_book;
    s8 F_sel_file;
    u8 F_page_no;
    u8 pad14[0x29 - 0x14];
    u8 blink_sw0;
    u8 pad2a[0x5C - 0x2A];
    s16 File_pos_x;
    s16 File_pos_y;
    u8 pad60[0xE08 - 0x60];
    struct { u32 tag; u32 mode; u16 tpage; u16 clut; } Dmode[24][2];
} STATUS;

typedef struct {
    u8 File_tag_bk[24];
} SAVE_DATA;

typedef struct {
    u32 Ot0[2][8];
    u8 pad1[0x23F8 - 0x40];
    u8 Cbuf_id;
    u8 pad2[0x6587];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct {
    u16 Page_max;
    u16 Back_h;
} FILE_DATA;

extern GLOBAL gGame;
#define G gGame
extern STATUS gStatus;
#define St gStatus
extern FILE_DATA File_data[];
#define File_data File_data
#define Memo(no) (File_data[(no)])
#define FILE_BOOK_FILES 8
#define FILE_STEP_PAGE 13
#define FILE_STEP_PAGE_END 14
#define OT_LIST 5
#define ST_POOL_1 ((SPRT*)0x8019C100)

#define setXY0(p,x,y) ((p)->x0 = (x), (p)->y0 = (y))
#define setWH(p,ww,hh) ((p)->w = (ww), (p)->h = (hh))
#define setUV0(p,u,v) ((p)->u0 = (u), (p)->v0 = (v))
#define setRGB0(p,r,g,b) ((p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b))

typedef unsigned int ULONG;
s32 getClut(s32, s32);
void addPrimToList(ULONG *, ULONG *);

/**
 * Draws file-view page navigation sprites (current file marker and left/right page arrows)
 * into the status screen OT, using blink/state to highlight the active page-change control.
 */
void drawFilePageNavigation(void) {
    register SPRT* sp;
    register ULONG* pOt;
    register STATUS* pSt;
    register ULONG page_max;
    register ULONG file_no;

    sp = ST_POOL_1;
    pOt = &G.Ot0[G.Cbuf_id][OT_LIST];
    pSt = &St;

    file_no = G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file];
    page_max = Memo(file_no).Page_max;

    if (G.Cbuf_id)
    {
        sp++;
    }

    setXY0(sp, St.File_pos_x, St.File_pos_y);
    addPrimToList(pOt, (ULONG*)sp);
    sp += 2;
    addPrimToList(pOt, (ULONG*)&St.Dmode[22][G.Cbuf_id]);

    setXY0(sp, 100, 60);
    addPrimToList(pOt, (ULONG*)sp);

    addPrimToList(pOt, (ULONG*)&St.Dmode[18][G.Cbuf_id]);
    sp += 2;
    if (St.F_page_no == page_max)
    {
        setWH(sp, 42, 14);
        setUV0(sp, 0x38, 0x0C);
        setXY0(sp, 280, 110);
        sp->clut = getClut(256, 490);
        if (St.Sub_rtn1 == FILE_STEP_PAGE_END)
        {
            setRGB0(sp, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sp, 0x30, 0x30, 0x30);
        }
    }
    else
    {
        setWH(sp, 12, 13);
        setUV0(sp, 0x2A, 0x0C);
        setXY0(sp, 282 + St.blink_sw0 * 3, 110);
        sp->clut = getClut(256, 492);
        if (St.Sub_rtn1 == FILE_STEP_PAGE || St.blink_sw0)
        {
            setRGB0(sp, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sp, 0x40, 0x40, 0x40);
        }
    }
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE || pSt->Sub_rtn1 == FILE_STEP_PAGE_END)
    {
        addPrimToList(pOt, (ULONG*)sp);
    }
    sp += 2;
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE || pSt->blink_sw0)
    {
        setRGB0(sp, 0x80, 0x80, 0x80);
    }
    else
    {
        setRGB0(sp, 0x40, 0x40, 0x40);
    }
    setXY0(sp, 12 - pSt->blink_sw0 * 3, 110);
    if (pSt->Sub_rtn1 == FILE_STEP_PAGE && pSt->F_page_no)
    {
        addPrimToList(pOt, (ULONG*)sp);
    }
    addPrimToList(pOt, (ULONG*)&St.Dmode[23][G.Cbuf_id]);
}
