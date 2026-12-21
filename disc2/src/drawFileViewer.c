/* identical to func_800724B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
typedef struct DR_MODE { ULONG tag; ULONG pad[2]; } DR_MODE;
typedef struct SPRT
{
    UCHAR pad0[4];
    UCHAR r;
    UCHAR g;
    UCHAR b;
    UCHAR pad7;
    SHORT x;
    SHORT y;
    UCHAR u;
    UCHAR v;
    USHORT clut;
    SHORT w;
    SHORT h;
} SPRT;
typedef struct STATUS
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR pad0[0x11 - 0x4];
    SCHAR F_sel_book;
    SCHAR F_sel_file;
    UCHAR F_page_no;
    UCHAR pad1[0x29 - 0x14];
    UCHAR blink_sw0;
    UCHAR pad2[0x5C - 0x2A];
    SHORT File_pos_x;
    SHORT File_pos_y;
    UCHAR pad3[0xE08 - 0x60];
    DR_MODE Dmode[24][2];
} STATUS;
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
typedef struct SAVE_DATA
{
    UCHAR File_tag_bk[64];
} SAVE_DATA;
typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
    UCHAR pad1[0x8980 - 0x23F9];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
typedef struct FILE_DATA
{
    USHORT Page_max;
    USHORT pad;
} FILE_DATA;
extern FILE_DATA gFileData[];
#define File_data gFileData
#define Memo(no) (File_data[(no)])
#define OT_LIST 5
#define FILE_BOOK_FILES 8
#define GET_FILE_STEP_PAGE 0
#define GET_FILE_STEP_PAGE_END 1
#define GET_FILE_STEP_NEXT_OUT 2
#define ST_POOL_1 ((SPRT*)0x8019C100)
#define setXY0(p, _a, _b) { (p)->x = (_a); (p)->y = (_b); }
#define setWH(p, _a, _b) { (p)->w = (_a); (p)->h = (_b); }
#define setUV0(p, _a, _b) { (p)->u = (_a); (p)->v = (_b); }
#define setRGB0(p, _r, _g, _b) { (p)->r = (_r); (p)->g = (_g); (p)->b = (_b); }
USHORT computeClut(INT, INT);
VOID addPrimitive(VOID*, VOID*);
/**
 * Draws the file (save/load) screen: positions the cursor and page-arrow sprites for the selected
 * file, links them and their draw modes into the current ordering table, and shows the page-end or
 * next-page indicator according to the current page and blink state.
 */
VOID drawFileViewer(VOID)
{
    register SPRT* sp;                  // next page or arrow sprite in ST_POOL_1
    register ULONG* pOt;                // ordering table list for sprites and draw modes
    register STATUS* pSt;
    register ULONG page_max;            // last page number of the selected file

    sp = ST_POOL_1;
    pOt = &G.Ot0[G.Cbuf_id][OT_LIST];
    pSt = &St;

    page_max = Memo(G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file]).Page_max;

    if (G.Cbuf_id)
    {
        sp++;
    }

    setXY0(sp, St.File_pos_x, St.File_pos_y);
    addPrimitive(pOt, sp);
    sp += 2;
    addPrimitive(pOt, &St.Dmode[0x16][G.Cbuf_id]);

    setXY0(sp, 100, 60);
    addPrimitive(pOt, sp);
    sp += 2;
    addPrimitive(pOt, &St.Dmode[0x12][G.Cbuf_id]);

    if (St.F_page_no == page_max)
    {
        setWH(sp, 42, 14);
        setUV0(sp, 0x38, 0x0C);
        setXY0(sp, 280, 110);
        sp->clut = computeClut(256, 490);
        if (St.Sub_rtn1 == GET_FILE_STEP_PAGE_END)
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
        sp->clut = computeClut(256, 492);
        setRGB0(sp, 0x80, 0x80, 0x80);
    }

    if (pSt->Sub_rtn1 < GET_FILE_STEP_NEXT_OUT)
    {
        addPrimitive(pOt, sp);
    }
    sp += 2;

    setRGB0(sp, 0x80, 0x80, 0x80);
    setXY0(sp, 12 - pSt->blink_sw0 * 3, 110);
    if (pSt->Sub_rtn1 == GET_FILE_STEP_PAGE && pSt->F_page_no)
    {
        addPrimitive(pOt, sp);
    }

    addPrimitive(pOt, &St.Dmode[0x17][G.Cbuf_id]);
}
