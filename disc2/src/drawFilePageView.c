/* identical to func_800761B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
extern FILE_DATA gFileData[];
#define File_data gFileData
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
s32 computeClut(s32, s32);
void addPrimitive(ULONG *, ULONG *);

/**
 * Draws the currently selected file page in the file viewer: the file image
 * sprites and the next/previous page indicators, including blink/highlight state
 * based on the current file-screen step.
 */
void drawFilePageView(void) {
    register SPRT* sprt;
    register ULONG* ot;
    register STATUS* status;
    register ULONG pageMax;
    register ULONG fileNo;

    sprt = ST_POOL_1;
    ot = &G.Ot0[G.Cbuf_id][OT_LIST];
    status = &St;

    fileNo = G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file];
    pageMax = Memo(fileNo).Page_max;

    if (G.Cbuf_id)
    {
        sprt++;
    }

    setXY0(sprt, St.File_pos_x, St.File_pos_y);
    addPrimitive(ot, (ULONG*)sprt);
    sprt += 2;
    addPrimitive(ot, (ULONG*)&St.Dmode[22][G.Cbuf_id]);

    setXY0(sprt, 100, 60);
    addPrimitive(ot, (ULONG*)sprt);

    addPrimitive(ot, (ULONG*)&St.Dmode[18][G.Cbuf_id]);
    sprt += 2;
    if (St.F_page_no == pageMax)
    {
        setWH(sprt, 42, 14);
        setUV0(sprt, 0x38, 0x0C);
        setXY0(sprt, 280, 110);
        sprt->clut = computeClut(256, 490);
        if (St.Sub_rtn1 == FILE_STEP_PAGE_END)
        {
            setRGB0(sprt, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sprt, 0x30, 0x30, 0x30);
        }
    }
    else
    {
        setWH(sprt, 12, 13);
        setUV0(sprt, 0x2A, 0x0C);
        setXY0(sprt, 282 + St.blink_sw0 * 3, 110);
        sprt->clut = computeClut(256, 492);
        if (St.Sub_rtn1 == FILE_STEP_PAGE || St.blink_sw0)
        {
            setRGB0(sprt, 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(sprt, 0x40, 0x40, 0x40);
        }
    }
    if (status->Sub_rtn1 == FILE_STEP_PAGE || status->Sub_rtn1 == FILE_STEP_PAGE_END)
    {
        addPrimitive(ot, (ULONG*)sprt);
    }
    sprt += 2;
    if (status->Sub_rtn1 == FILE_STEP_PAGE || status->blink_sw0)
    {
        setRGB0(sprt, 0x80, 0x80, 0x80);
    }
    else
    {
        setRGB0(sprt, 0x40, 0x40, 0x40);
    }
    setXY0(sprt, 12 - status->blink_sw0 * 3, 110);
    if (status->Sub_rtn1 == FILE_STEP_PAGE && status->F_page_no)
    {
        addPrimitive(ot, (ULONG*)sprt);
    }
    addPrimitive(ot, (ULONG*)&St.Dmode[23][G.Cbuf_id]);
}
