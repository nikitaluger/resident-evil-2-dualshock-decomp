/* identical to func_8006C6E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct MODEL_WORK
{
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
} MODEL_WORK;

typedef struct FILE_DATA
{
    USHORT Page_max;
    USHORT Back_h;
} FILE_DATA;

typedef struct STATUS
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR Sub_rtn3;
    UCHAR Sub_rtn4;
    UCHAR Sub_rtn5;
    UCHAR Sub_rtn6;
    UCHAR Equip_item_no;
    UCHAR Equip_item_no_old;
    UCHAR Equip_item_id;
    UCHAR Equip_item_id_old;
    UCHAR Icursol_main;
    UCHAR Icursol_sub;
    UCHAR Mcursol0;
    UCHAR Mcursol1;
    UCHAR St_type;
    SCHAR F_sel_book;
    SCHAR F_sel_file;
    UCHAR F_page_no;
    UCHAR Itembox_tpage;
    UCHAR Fread_char;
    UCHAR Exit_flg;
    UCHAR Same_id_work_no;
    UCHAR Using_item_no;
    UCHAR File_flg;
    UCHAR Map_no;
    UCHAR Pl_chenge_flg;
    SCHAR Add_cp_x0;
    SCHAR Add_cp_y0;
    SCHAR X0;
    SCHAR Y0;
    SCHAR Add_cp_x1;
    SCHAR Add_cp_y1;
    SCHAR X1;
    SCHAR Y1;
    UCHAR Ibox_sel;
    SCHAR Ibox_moxe;
    UCHAR Mixed_id;
    UCHAR Mixed_pix_no;
    UCHAR blink_timer0;
    UCHAR blink_sw0;
    UCHAR blink_timer1;
    UCHAR blink_sw1;
    SHORT Machinegun_trg;
    SHORT Goffset_add;
    SHORT F_move_x;
    SHORT F_move_y;
    SHORT Itemlist_pos_x;
    SHORT Itemlist_pos_y;
    SHORT Message_pos_x;
    SHORT Message_pos_y;
    SHORT Status_pos_x;
    SHORT Status_pos_y;
    SHORT Sub_pos_x;
    SHORT Sub_pos_y;
    SHORT Menu0_pos_x;
    SHORT Menu0_pos_y;
    SHORT Menu1_pos_x;
    SHORT Menu1_pos_y;
    SHORT Frame_pos_x;
    SHORT Frame_pos_y;
    SHORT Ibox_pos_x;
    SHORT Ibox_pos_y;
    SHORT Map_pos_x;
    SHORT Map_pos_y;
    SHORT Map_offset_x;
    SHORT Map_offset_y;
    SHORT File_pos_x;
    SHORT File_pos_y;
    SHORT Ecg_x;
    SCHAR Recover_type;
    SCHAR Ecg_rtn;
    SHORT Heal_x;
    SHORT Cure_y;
    MODEL_WORK Fmodel[30];
} STATUS;

typedef struct SAVE_DATA
{
    UCHAR pad[0x580];
    UCHAR File_tag_bk[24];
} SAVE_DATA;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    ULONG* pOt0;
    ULONG Ot1[2][1024];
    ULONG* pOt1;
    ULONG Ot2[2][16];
    ULONG* pOt2;
    UCHAR Padd_data[2][36];
    ULONG Padd;
    ULONG Padd_trg;
    USHORT Padd1;
    USHORT Padd1_trg;
    USHORT Padd2;
    USHORT Padd2_trg;
    ULONG Key;
    ULONG Key_trg;
    UCHAR pad0[0x398C - 0x212C];
    ULONG System_flg;
    UCHAR pad1[0x3A08 - 0x3990];
    UCHAR Ctpage;
    UCHAR Cclut;
    UCHAR pad2[0x8400 - 0x3A0A];
    SAVE_DATA SaveData;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS gStatusWork;
#define St gStatusWork
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
extern FILE_DATA gFileData[];
#define File_data gFileData

#define ST_FILE_TS 223
#define ST_TMD_A ((UCHAR*)0x8019C300)
#define ST_TMD_B ((UCHAR*)0x8019C94C)
#define ST_TMD_C ((UCHAR*)0x8019C9D8)
#define ST_LOAD_BUF ((UCHAR*)0x801A0000)
#define ST_LOAD_BUF2 ((UCHAR*)0x801A8220)
#define ST_FILE_BOOK_NUM 3
#define FILE_BOOK_NUM 3
#define FILE_BOOK_FILES 8
#define FILE_TAG_NONE 0xFF
#define CD_READ_VSYNC 0
#define ST_MENU_SELECT 2
#define FILE_STEP_INIT 0
#define FILE_STEP_OPEN 1
#define FILE_STEP_CLOSE 2
#define FILE_STEP_BOOK_SELECT 3
#define FILE_STEP_BOOK_PREV 4
#define FILE_STEP_BOOK_NEXT 5
#define FILE_STEP_ZOOM_IN 6
#define FILE_STEP_ZOOM_OUT 7
#define FILE_STEP_BOOK_OPEN 8
#define FILE_STEP_BOOK_CLOSE 9
#define FILE_STEP_FILE_SELECT 10
#define FILE_STEP_READ_IN 11
#define FILE_STEP_READ_OUT 12
#define FILE_STEP_PAGE 13
#define FILE_STEP_PAGE_END 14
#define FILE_STEP_NEXT_OUT 15
#define FILE_STEP_NEXT_IN 16
#define FILE_STEP_PREV_OUT 17
#define FILE_STEP_PREV_IN 18
#define ST_STATE_CLEAR 0
#define FILE_LOAD_WAIT 14
#define ANGLE_360 4096
#define ANGLE_270 (ANGLE_360 * 3 / 4)
#define ANGLE_90 (ANGLE_360 / 4)
#define KEY_CONFIRM 0x1000
#define KEY_CANCEL 0x2000
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define SYS_PAD_REPEAT (1UL << 31)
#define TASK_AUX 2
#define TCB_FREE 0
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CURSOR 0x04
#define SOUND_CORE_CANCEL 0x05
#define SOUND_CORE_CONFIRM 0x06
#define SOUND_CORE_PAGE 0x08
#define SOUND_CORE_FILE_BOOK 0x0A
#define SE_BANK_SFT 24
#define SE_NO_SFT 16
#define SE_BANK(bank) ((bank) << SE_BANK_SFT)
#define SE_NO(no) ((no) << SE_NO_SFT)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SoundEffect(bank, no, mode, pVec) soundEffect(SE_STAD(bank, no, mode), pVec)
#define MOJI_PRI_TEXT 2
#define ITEM_FILE_TOP 104
#define BG_MODE_CLEAR 2
#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define BgSetMode(mode, r, g, b) bgSetMode(mode, RGB(r, g, b))
#define SysFlag(mask) (G.System_flg & (mask))
#define CTPAGE(g) (*(USHORT*)&(g).Ctpage)
#define CLUT_PAGE(tpage, clut) ((tpage) | ((clut) << 8))
#define SetTexturePage(tpage, clut) (CTPAGE(G) = CLUT_PAGE(tpage, clut))
#define pKeyPressPad1(mask) (pG->Padd1 & (mask))
#define pKeyPress(mask) (pG->Key_trg & (mask))
#define Memo(no) (File_data[(no)])

ULONG cdReadSectors(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);
INT getTaskStatus(ULONG Level);
VOID startTaskSlot(ULONG Level, CODE_PTR pFuncall);
VOID textureMoveAll(MODEL_WORK* pMw, INT tex_page, ULONG mvmu, INT clut_plus);
VOID bgSetMode(ULONG Mode, ULONG Rgb);
ULONG buildGt3Packets(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);
ULONG buildGt4Packets(MODEL_WORK* pMw, ULONG* G_packet, ULONG Flg);
VOID soundEffect(ULONG bits, VECTOR* pVec);
VOID drawItemName(LONG x, LONG y, ULONG at, ULONG id);
VOID readFilePage(VOID);
VOID moveFileSelectCursor(ULONG type);
VOID initWindowFramePrims(ULONG type);
VOID drawStatusWindowFrame(ULONG type);
VOID initFileScreenSpritePrims(VOID);
VOID drawFilePageArrows(VOID);
VOID initFilePagePrims(VOID);
VOID drawFilePageView(VOID);
VOID drawFileBooks(VOID);
VOID memCopyBytes(VOID* p, VOID* q, LONG r);
VOID loadTimImage(ULONG* pTim_Adr);
ULONG setTmdTexture(ULONG Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/**
 * One step of the file/inventory menu: a state machine on St.Sub_rtn1 that opens the file screen,
 * browses the file books and the selected file, pages through file contents loaded from CD, and draws
 * the book/page sprites. It handles pad input, plays menu sounds, and starts the auxiliary file-page
 * reader task.
 */
VOID updateFileMenu(VOID)
{
    static UCHAR add[12] =
    {
        1, 2, 4, 6, 8, 10, 16, 32, 48, 64, 96, 112
    };
    register MODEL_WORK* pOm;
    register GLOBAL* pG;
    register STATUS* pSt;
    register ULONG* pw;
    register ULONG page_max;
    register ULONG old_file;
    register ULONG i;
    register ULONG j;
    register ULONG ctpage_code;

    pG = &G;
    pSt = &St;
    pw = (ULONG*)ST_TMD_C;

    St.Exit_flg = 0;

    switch (St.Sub_rtn1)
    {
    case FILE_STEP_INIT:
        cdReadSectors(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, CD_READ_VSYNC, (UCHAR*)"FILE TIM TM2");

        SetTexturePage(23, 9);
        loadTimImage((ULONG*)ST_LOAD_BUF);

        memCopyBytes(ST_TMD_A, (ST_LOAD_BUF + 0x4E20), 1612);
        setTmdTexture(1, (ULONG*)ST_TMD_A, 0x17, 9);

        memCopyBytes(ST_TMD_B, (ST_LOAD_BUF + 0x546C), 140);
        setTmdTexture(1, (ULONG*)ST_TMD_B, 0x17, 9);

        i = 3;
        while (i)
        {
            i--;
            pOm = &St.Fmodel[i * 10];

            pOm->pTmd = (ULONG*)(ST_TMD_A + 0xC);
            pOm->pTmd2 = (ULONG*)(ST_TMD_A + 0x28);
            pOm->Poly_rgb = 0x808080;

            pOm->Old_x = pOm->Pos_x = 0;
            pOm->Old_y = pOm->Pos_y = 0;
            pOm->Old_z = pOm->Pos_z = 0;

            pOm->Cdir_x = 0;
            pOm->Cdir_y = ANGLE_270;
            pOm->Cdir_z = 0;
            pOm->pSuper = (ULONG*)&GsIDMATRIX;
            *(MATRIX*)pOm->M = GsIDMATRIX;

            pw = (ULONG*)buildGt3Packets(pOm, pw, 0);

            pw = (ULONG*)buildGt4Packets(pOm, pw, 0);

            textureMoveAll(pOm, 23, 0, i + 489);

            j = 8;
            while (j)
            {
                j--;
                pOm = &St.Fmodel[i * 10 + j + 1];

                pOm->pTmd = (ULONG*)(ST_TMD_B + 0xC);
                pOm->pTmd2 = (ULONG*)(ST_TMD_B + 0x28);
                pOm->Poly_rgb = 0x808080;

                pOm->Cdir_x = pOm->Old_x = pOm->Pos_x = 0;
                pOm->Cdir_y = pOm->Old_y = pOm->Pos_y = 0;
                pOm->Cdir_z = pOm->Old_z = pOm->Pos_z = 0;

                pOm->pSuper = (ULONG*)St.Fmodel[i * 10].M;
                *(MATRIX*)pOm->M = GsIDMATRIX;

                pw = (ULONG*)buildGt3Packets(pOm, pw, 0);

                pw = (ULONG*)buildGt4Packets(pOm, pw, 0);
            }
        }

        initWindowFramePrims(1);
        initFileScreenSpritePrims();

        pSt->Frame_pos_y = 286;
        pSt->F_move_x = ANGLE_90;

        pSt->F_sel_book = 0;
        pSt->F_sel_file = 0;
        pSt->Goffset_add = 0;

        if (G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
        {
            pSt->F_sel_file = 0;
        }
        else
        {
            moveFileSelectCursor(0);
        }

        pSt->Sub_rtn1 = FILE_STEP_OPEN;
        pSt->Sub_rtn2 = 0;

    case FILE_STEP_OPEN:
        if (pSt->Sub_rtn2++ >= 12)
        {
            pSt->Sub_rtn1 = FILE_STEP_BOOK_SELECT;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Message_pos_y += (pSt->Sub_rtn2 + 1) * 2;
        pSt->Frame_pos_y -= (pSt->Sub_rtn2 + 2) * 2;
        pSt->Sub_pos_x -= 6;
        drawFilePageArrows();
        drawFileBooks();
        break;
    case FILE_STEP_CLOSE:
        if (pSt->Sub_rtn2++ >= 12)
        {
            pSt->Sub_rtn0 = ST_MENU_SELECT;
            pSt->Sub_rtn1 = FILE_STEP_INIT;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Message_pos_y -= 14;
        pSt->Frame_pos_y += 13;
        pSt->Sub_pos_x += 6;
        drawFilePageArrows();
        drawFileBooks();
        break;
    case FILE_STEP_BOOK_SELECT:
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (pKeyPressPad1(PAD_LEFT))
            {
                pSt->Sub_rtn1 = FILE_STEP_BOOK_PREV;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_FILE_BOOK, SE_2D, NULL);
            }
            if (pKeyPressPad1(PAD_RIGHT))
            {
                pSt->Sub_rtn1 = FILE_STEP_BOOK_NEXT;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_FILE_BOOK, SE_2D, NULL);
            }
        }
        if (pKeyPress(KEY_CONFIRM) && G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
        {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = FILE_STEP_ZOOM_IN;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        }
        else if (pKeyPress(KEY_CANCEL))
        {
            pSt->Sub_rtn1 = FILE_STEP_CLOSE;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        }
        drawFilePageArrows();
        drawFileBooks();
        break;
    case FILE_STEP_BOOK_PREV:
    case FILE_STEP_BOOK_NEXT:
        if (pSt->Sub_rtn2++ >= 12)
        {
            if (pSt->Sub_rtn1 == FILE_STEP_BOOK_PREV)
            {
                pSt->F_sel_book--;
                if (pSt->F_sel_book < 0)
                {
                    pSt->F_sel_book = FILE_BOOK_NUM - 1;
                }
            }
            else
            {
                pSt->F_sel_book++;
                if (pSt->F_sel_book >= FILE_BOOK_NUM)
                {
                    pSt->F_sel_book = 0;
                }
            }
            if (G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES] != FILE_TAG_NONE)
            {
                pSt->F_sel_file = 0;
            }
            else
            {
                moveFileSelectCursor(0);
            }
            pSt->F_move_x = ANGLE_90;
            pSt->F_move_y = 0;
            pSt->Sub_rtn1 = FILE_STEP_BOOK_SELECT;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = ST_STATE_CLEAR;
            if (pKeyPressPad1(PAD_LEFT))
            {
                pSt->Sub_rtn1 = FILE_STEP_BOOK_PREV;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_FILE_BOOK, SE_2D, NULL);
            }
            if (pKeyPressPad1(PAD_RIGHT))
            {
                pSt->Sub_rtn1 = FILE_STEP_BOOK_NEXT;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_FILE_BOOK, SE_2D, NULL);
            }
        }
        else
        {
            if (pSt->Sub_rtn1 == FILE_STEP_BOOK_PREV)
            {
                pSt->F_move_x -= pSt->Sub_rtn2 * 16;
            }
            else
            {
                pSt->F_move_x += pSt->Sub_rtn2 * 16;
            }
        }
        drawFilePageArrows();
        drawFileBooks();
        break;
    case FILE_STEP_ZOOM_IN:
        if (pSt->Sub_rtn2++ >= 11)
        {
            pSt->Sub_rtn1 = FILE_STEP_BOOK_OPEN;
            pSt->Sub_rtn2 = 0;
        }
        else
        {
            pSt->Goffset_add += (SHORT)(pSt->Sub_rtn2 * 4 + 20);
        }
        drawFileBooks();
        break;
    case FILE_STEP_ZOOM_OUT:
        if (pSt->Sub_rtn2++ >= 11)
        {
            pSt->Sub_rtn1 = FILE_STEP_BOOK_SELECT;
            pSt->Sub_rtn2 = 0;
        }
        else
        {
            pSt->Goffset_add -= (SHORT)(pSt->Sub_rtn2 * 4 + 20);
        }
        drawFileBooks();
        break;
    case FILE_STEP_BOOK_OPEN:
    case FILE_STEP_BOOK_CLOSE:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == FILE_STEP_BOOK_OPEN)
            {
                pSt->Sub_rtn1 = FILE_STEP_FILE_SELECT;
            }
            else
            {
                pSt->Sub_rtn1 = FILE_STEP_ZOOM_OUT;
            }
            pSt->Sub_rtn2 = 0;
        }
        drawFileBooks();
        break;
    case FILE_STEP_FILE_SELECT:
        old_file = pSt->F_sel_file;
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (pKeyPressPad1(PAD_UP))
            {
                moveFileSelectCursor(1);
            }
            if (pKeyPressPad1(PAD_DOWN))
            {
                moveFileSelectCursor(0);
            }
            if (old_file != pSt->F_sel_file)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (pKeyPress(KEY_CONFIRM) && G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES + pSt->F_sel_file] != FILE_TAG_NONE)
        {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = FILE_STEP_READ_IN;
            initFilePagePrims();
            pSt->Fread_char = 0;
            startTaskSlot(TASK_AUX, readFilePage);
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        }
        else if (pKeyPress(KEY_CANCEL))
        {
            pSt->Sub_rtn1 = FILE_STEP_BOOK_CLOSE;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        }
        drawItemName(16, 203, MOJI_PRI_TEXT, G.SaveData.File_tag_bk[pSt->F_sel_book * FILE_BOOK_FILES + pSt->F_sel_file] + ITEM_FILE_TOP);
        drawFileBooks();
        break;
    case FILE_STEP_READ_IN:
        if (pSt->Sub_rtn2++ >= 14)
        {
            if (getTaskStatus(TASK_AUX) != TCB_FREE)
            {
                pSt->Sub_rtn2 = FILE_LOAD_WAIT;
                break;
            }
            SetTexturePage(23, 9);
            loadTimImage((ULONG*)ST_LOAD_BUF);
            ctpage_code = ((ULONG)&G.Ctpage + 0x10000UL) ^ (ULONG)pSt;
            *(USHORT*)((ctpage_code ^ (ULONG)pSt) - 0x10000UL) = CLUT_PAGE(23, 10);
            loadTimImage((ULONG*)ST_LOAD_BUF2);
            pSt->Sub_rtn1 = FILE_STEP_NEXT_IN;
            pSt->Sub_rtn2 = 0;
            pSt->File_pos_x = 312;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PAGE, SE_2D, NULL);
            BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
            break;
        }
        else
        {
            pSt->Frame_pos_y += 22;
            pSt->Status_pos_x -= 22;
            pSt->Menu0_pos_y -= 19;
            pSt->Itemlist_pos_x += 21;
            pSt->Message_pos_y += 21;
        }
        drawFileBooks();
        break;
    case FILE_STEP_READ_OUT:
RTN_8:
        if (pSt->Sub_rtn2++ >= 13)
        {
            BgSetMode(BG_MODE_CLEAR, 8, 8, 32);
            pSt->Sub_rtn1 = FILE_STEP_FILE_SELECT;
            pSt->Sub_rtn2 = 0;
            pSt->Frame_pos_y -= 22;
            pSt->Status_pos_x += 22;
            pSt->Menu0_pos_y += 19;
            pSt->Itemlist_pos_x -= 21;
            pSt->Message_pos_y -= 21;
        }
        else
        {
            pSt->Frame_pos_y -= 22;
            pSt->Status_pos_x += 22;
            pSt->Menu0_pos_y += 19;
            pSt->Itemlist_pos_x -= 21;
            pSt->Message_pos_y -= 21;
        }
        drawFileBooks();
        break;
    case FILE_STEP_PAGE:
        page_max = Memo((UINT)G.SaveData.File_tag_bk[St.F_sel_book * FILE_BOOK_FILES + St.F_sel_file]).Page_max;
        if (pSt->blink_sw0)
        {
            if (pSt->blink_timer0 < 10)
            {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 2;
        }
        else
        {
            if (pSt->blink_timer0 >= 0x33)
            {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 2;
        }
        if (pKeyPress(KEY_CANCEL))
        {
            cdReadSectors(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, CD_READ_VSYNC, (UCHAR*)"FILE TIM TM2");
            SetTexturePage(23, 9);
            loadTimImage((ULONG*)ST_LOAD_BUF);
            pSt->Sub_rtn1 = FILE_STEP_READ_OUT;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            goto RTN_8;
        }
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (pKeyPressPad1(PAD_RIGHT | PAD_LEFT))
            {
                do
                {
                    if (pKeyPressPad1(PAD_RIGHT))
                    {
                        if (pSt->F_page_no < page_max)
                        {
                            pSt->F_page_no++;
                            pSt->Sub_rtn1 = FILE_STEP_NEXT_OUT;
                            goto file_page_load;
                        }
                        {
                            pSt->Sub_rtn1 = FILE_STEP_PAGE_END;
                            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                        }
                    }
                    if (pKeyPressPad1(PAD_LEFT) && pSt->F_page_no)
                    {
                        pSt->F_page_no--;
                        pSt->Sub_rtn1 = FILE_STEP_PREV_OUT;
file_page_load:
                        switch (0) default: SoundEffect(SE_BANK_CORE, SOUND_CORE_PAGE, SE_2D, NULL);
                        pSt->Fread_char = 1;
                        startTaskSlot(TASK_AUX, readFilePage);
                    }
                } while (0);
            }
        }
        drawFilePageView();
        break;
    case FILE_STEP_PAGE_END:
        if (pKeyPress(KEY_CONFIRM | KEY_CANCEL))
        {
            cdReadSectors(ST_FILE_TS, (ULONG*)ST_LOAD_BUF, CD_READ_VSYNC, (UCHAR*)"FILE TIM TM2");
            SetTexturePage(23, 9);
            loadTimImage((ULONG*)ST_LOAD_BUF);
            pSt->Sub_rtn1 = FILE_STEP_READ_OUT;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            goto RTN_8;
        }
        if (SysFlag(SYS_PAD_REPEAT) && pKeyPressPad1(PAD_LEFT))
        {
            pSt->Sub_rtn1 = FILE_STEP_PAGE;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        drawFilePageView();
        break;
    case FILE_STEP_NEXT_OUT:
    case FILE_STEP_NEXT_IN:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == FILE_STEP_NEXT_OUT)
            {
                if (getTaskStatus(TASK_AUX) != TCB_FREE)
                {
                    pSt->Sub_rtn2 = FILE_LOAD_WAIT;
                    goto W_EXIT;
                }
                SetTexturePage(23, 10);
                loadTimImage((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = 312;
                pSt->Sub_rtn1 = FILE_STEP_NEXT_IN;
            }
            else
            {
                pSt->Sub_rtn1 = FILE_STEP_PAGE;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        else
        {
            if (pSt->Sub_rtn1 == FILE_STEP_NEXT_OUT)
            {
                pSt->File_pos_x -= add[pSt->Sub_rtn2];
            }
            else
            {
                pSt->File_pos_x -= add[11 - pSt->Sub_rtn2];
            }
        }
        drawFilePageView();
        break;
    case FILE_STEP_PREV_OUT:
    case FILE_STEP_PREV_IN:
        if (pSt->Sub_rtn2++ >= 11)
        {
            if (pSt->Sub_rtn1 == FILE_STEP_PREV_OUT)
            {
                if (getTaskStatus(TASK_AUX) != TCB_FREE)
                {
                    pSt->Sub_rtn2 = FILE_LOAD_WAIT;
                    goto W_EXIT;
                }
                SetTexturePage(23, 10);
                loadTimImage((ULONG*)ST_LOAD_BUF);
                pSt->File_pos_x = -262;
                pSt->Sub_rtn1 = FILE_STEP_PREV_IN;
            }
            else
            {
                pSt->Sub_rtn1 = FILE_STEP_PAGE;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        else
        {
            if (pSt->Sub_rtn1 == FILE_STEP_PREV_OUT)
            {
                pSt->File_pos_x += add[pSt->Sub_rtn2];
            }
            else
            {
                pSt->File_pos_x += add[11 - pSt->Sub_rtn2];
            }
        }
W_EXIT:
        drawFilePageView();
    }
    drawStatusWindowFrame(1);
}
