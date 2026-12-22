/* identical to func_801C1824 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned int ULONG;
typedef unsigned int UINT;
typedef short SHORT;
typedef int INT;
typedef char CHAR;
typedef signed char SCHAR;
typedef int LONG;

typedef struct RECT { SHORT x, y, w, h; } RECT;
typedef struct DR_MOVE { UCHAR b[0x18]; } DR_MOVE;
typedef struct CFILE_INFO
{
    UCHAR title[15][22];
    UCHAR num;
    ULONG total_size;
    ULONG size[15];
} CFILE_INFO;
typedef struct CFILE_INFO_S
{
    UCHAR Pl;
    UCHAR Save_area;
    USHORT Save_cnt;
} CFILE_INFO_S;
typedef struct SAVE_BLOCK
{
    ULONG Game_play_time;
    ULONG Front_play_time;
    UCHAR Max_item_num;
    UCHAR Stereo;
    UCHAR Pl_id;
    UCHAR Save_area;
    UCHAR Vol_Se;
    UCHAR Vol_Bgm;
    UCHAR Key_idx;
    UCHAR Pl_poison_down;
    USHORT Pl_poison_timer;
    USHORT Dummy16;
    ULONG Status_bak;
    UCHAR Equip_id;
    UCHAR Equip_no;
    SHORT Pl_life;
    USHORT Zonbi_cnt;
    USHORT Cure_cnt;
    USHORT Save_cnt;
    UCHAR Rest[0x80 - 0x22];
} SAVE_BLOCK;

typedef struct MWORK
{
    UCHAR Port;
    UCHAR Cdisp;
    UCHAR Input_wait;
    SCHAR Cursor_x;
    UCHAR F_num[16];
    UCHAR Wait_cnt;
    UCHAR Scrl_ofs;
    UCHAR Scrl_disp;
    UCHAR Pad_stop;
    SHORT Bg_kido;
    SHORT Scrl_cnt;
    UCHAR Card_err_flg;
    UCHAR Card_poll_req;
    UCHAR Card_ready;
    UCHAR Cursor_old;
    ULONG Total_size;
    RECT Bg_rect;
    CFILE_INFO File_info;
    CFILE_INFO_S File_info_s[15];
    UCHAR Card[0x800];
    DR_MOVE Scrl_mask[2][2];
    SAVE_BLOCK Save_info[15];
    UCHAR Ident_sel;
    UCHAR Sel_active_flg;
    UCHAR Mark_pulse;
    SCHAR Mark_step;
    UCHAR Win_show_flg;
    UCHAR Unk_11D9;
    SHORT Win_kido;
    RECT Win_rect[2];
} MWORK;

typedef struct GMIN { UCHAR pad[0x40]; s32 *pOt0; } GMIN;
extern GMIN gGpuWork;
#define G gGpuWork
#define OT_CARD_MASK 1

typedef struct DRAW_MIN { UCHAR pad[8]; SHORT ofs[2]; } DRAW_MIN;
typedef struct DBUF_MIN { DRAW_MIN Draw; } DBUF_MIN;

extern MWORK *gSaveScreenWork;
extern UCHAR gCardMesData[];
extern USHORT gCardMesOfs[];
extern UCHAR gSaveSlotNameCharOfs[];
extern UCHAR gSaveScreenPrevCursorX;
extern UCHAR g_cursorMoji[];
extern DBUF_MIN *gStatusScreenWork;
extern s32 *g_pOt0;

#define pMwork gSaveScreenWork
#define card_mes_data gCardMesData
#define card_mes_ofs gCardMesOfs
#define Mc_slot_ofs gSaveSlotNameCharOfs
#define Cursor_x_old gSaveScreenPrevCursorX
#define G_pOt0 g_pOt0
#define MemCardMessage(Msg) (&card_mes_data[card_mes_ofs[Msg]])
#define Memcpy(d, s, n) memCopyBytes((UCHAR*)(d), (UCHAR*)(s), (n))
#define Mess_print(x, y, mes, attr) drawMessageText((x), (y), (UCHAR*)(mes), (attr))
#define Mess_center_x(msg, mode) getMessageCenterX((msg), (mode))
#define Mess_width(msg) getMessageWidth((msg))
#define Cursor_disp(x, y) DrawSaveScreenCursor((x), (y))
#define Card_blink_head(mode) drawMemoryCardBlinkPrompt((mode))
#define Print14 drawMojiText
#define AddPrim(ot, p) addPrimitive((void*)(ot), (void*)(p))
#define SoundEffect(bank, no, mode, pVec) soundEffect((((bank) << 24) | ((no) << 16) | ((mode) << 8)), (s32)(pVec))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), ((r) | ((g) << 8) | ((b) << 16)), (void*)(rect))

#define MOJI_PRI_FRONT 0
#define MOJI_PRI_TEXT 2
#define MOJI_COL(c) ((c) << 4)
#define MOJI_PROPORTIONAL (1 << 14)
#define PRINT_GREY 0
#define PRINT_GREEN 1
#define PRINT_DARK_GREY 3
#define SCREEN_Y 240
#define MC_PROP_MODE 1
#define MC_PROP_ATTR MOJI_PROPORTIONAL
#define MC_EXIT_CENTRE_MESS 18
#define MC_IDENT_MESS 70
#define MC_IDENT_HEAD_X (-19)
#define MC_IDENT_ITEM_X (-5)
#define MC_IDENT_CURSOR_X (-33)
#define MC_IDENT_ATTR (MOJI_PROPORTIONAL | MOJI_PRI_TEXT)
#define MC_MARK_X MC_CURSOR_X
#define MC_CURSOR_X ((104 - (SHORT)Mess_width(34)) / 2 - 7)
#define MC_LIST_NO_X ((104 - (SHORT)Mess_width(34)) / 2 + 2)
#define MC_LIST_DOT_X ((104 - (SHORT)Mess_width(34)) / 2 + 25)
#define MC_LIST_NAME_X ((104 - (SHORT)Mess_width(34)) / 2 + 37)
#define MC_LIST_INFO_X ((104 - (SHORT)Mess_width(34)) / 2 + 37 + (SHORT)Mess_width(34))
#define MC_FORMAT_X ((SHORT)Mess_center_x(CMOJI_13, 1))
#define MC_DOT_CODE 1
#define MC_YESNO_X 139
#define MC_YESNO_CURSOR_X 123
#define MC_ARROW_X 153
#define MC_ARROW_UP 0x9C
#define MC_NAME_LEN 14
#define STAT_SAVEGAME_EX (1UL << 14)
#define STAT_EASY_MODE (1UL << 26)
#define STAT_SCENARIO_B (1UL << 30)
#define PLD_00 0x00
#define PLD_0B 0x0B
#define PLD_0C 0x0C
#define PLD_0D 0x0D
#define PLD_0E 0x0E
#define PLD_10 0x10
#define SE_BANK_ROOM 2
#define SE_2D 0

enum
{
    CMOJI_00, CMOJI_01, CMOJI_02, CMOJI_03, CMOJI_04, CMOJI_05, CMOJI_06, CMOJI_07, CMOJI_08, CMOJI_09, CMOJI_10,
    CMOJI_11, CMOJI_12, CMOJI_13, CMOJI_14, CMOJI_15, CMOJI_16, CMOJI_17
};
enum
{
    EMESS_0, EMESS_1, EMESS_2, EMESS_3, EMESS_4, EMESS_5, EMESS_6, EMESS_7, EMESS_8, EMESS_9, EMESS_10
};
enum
{
    SLOT_CHECK, USE_CARD, SEL_SLOT, ERR_MESS, CHECK_WAIT, NOW_CHECKING, CARD_CHECK, FILE_SEL, READY,
    SAVE_MESS, SAVE_MESS2, SAVE, SAVE_DEMO, LOAD, LOAD2, FORMAT_CHECK, FORMAT, ERR_MESS2,
    OVERWRITE, SCRL_UP, SCRL_DOWN, PAGE_CHANGE, OTHER_SLOT, EXIT_CHECK, IDENT_SEL
};

s32 getMessageCenterX(s32, s32);
s32 getMessageWidth(s32);
void drawMessageText(ULONG, ULONG, UCHAR*, ULONG);
void memCopyBytes(UCHAR*, UCHAR*, s32);
void DrawSaveScreenCursor(s32, s32);
void drawMemoryCardBlinkPrompt(s32);
LONG drawMojiText(ULONG, ULONG, ULONG, ULONG, UCHAR*, ...);
void fadeAdjust(s32, s32, s32, void*);
void addPrimitive(void*, void*);
void soundEffect(s32, s32);

/**
 * Draws the memory card screen UI for the current menu state (slot select, file list, save/load/format
 * prompts, and error messages). It renders text, cursor, scrolling file rows, and fades the
 * background/identity window panels.
 */
VOID drawMemoryCardScreen(INT screenState, INT screenMode, UINT cursor, INT errorCode)
{
    ULONG row;                            // visible file row
    ULONG showBackground;                     // 1 when the background panel fade ramps up
    ULONG fileNo;                           // save slot number of this row
    ULONG textColor;                          // text colour index
    MWORK* p;                           // alias of pMwork
    UCHAR Mess_work[67];                // row text build buffer, 0xFE terminated
    SAVE_BLOCK* pSave_info;             // save block of this row
    UCHAR nameLen;                     // length of the name prefix (offset of its 0xFE)
    UCHAR* textPtr;                        // write position in Mess_work
    UCHAR typingDone;                      // typing animation reached the last character
    ULONG showWindow;                      // 1 when the identity window fade ramps up
    ULONG rowY;                          // row Y shared by the two number prints
    ULONG rowLimit;                          // copy of i for the loop test

    p = pMwork;
    showBackground = 0;
    showWindow = 0;
    switch (screenState)
    {
    case SLOT_CHECK:
        break;
    case SEL_SLOT:
        if (screenMode == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_05, MC_PROP_MODE), 64, MemCardMessage(CMOJI_05), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 144, MemCardMessage(CMOJI_00), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_06, MC_PROP_MODE), 64, MemCardMessage(CMOJI_06), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 144, MemCardMessage(CMOJI_01), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 96, MemCardMessage(CMOJI_02), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 120, MemCardMessage(CMOJI_03), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Cursor_disp((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE) - 0x10, cursor * 0x18 + 0x60);
        break;
    case IDENT_SEL:
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_HEAD_X, 44, MemCardMessage(68), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 64, MemCardMessage(70), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 84, MemCardMessage(71), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_HEAD_X, 120, MemCardMessage(69), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 140, MemCardMessage(72), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 160, MemCardMessage(73), MC_IDENT_ATTR);
        showWindow = 1;
        if (pMwork->Cdisp == 0)
        {
            if (cursor != 0)
            {
                drawMojiText((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_CURSOR_X, 0x78, PRINT_GREY, MOJI_PRI_FRONT, (UCHAR*)g_cursorMoji, 0);
            }
            else
            {
                drawMojiText((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_CURSOR_X, 0x2C, PRINT_GREY, MOJI_PRI_FRONT, (UCHAR*)g_cursorMoji, 0);
            }
        }
        break;
    case OVERWRITE:
        Mess_print((SHORT)Mess_center_x(CMOJI_08, MC_PROP_MODE), 178, MemCardMessage(CMOJI_08), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
        Mess_print(MC_YESNO_X, 196, MemCardMessage(CMOJI_09), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Mess_print(MC_YESNO_X, 214, MemCardMessage(CMOJI_10), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Cursor_disp(MC_YESNO_CURSOR_X, cursor * 0x12 + 0xC4);
        drawMojiText(MC_MARK_X, p->Cursor_old * 0x14 + 0x38, PRINT_DARK_GREY, MOJI_PRI_FRONT, (UCHAR*)g_cursorMoji, 0);
    case FILE_SEL:
    case READY:
    case SAVE_MESS:
    case SAVE_MESS2:
    case SAVE:
    case SAVE_DEMO:
    case LOAD:
    case ERR_MESS2:
    case SCRL_UP:
    case SCRL_DOWN:
        Card_blink_head(screenMode);
        for (row = 0; (rowLimit = row, (p->Scrl_cnt != 0) ? rowLimit < 6 : rowLimit < 5); row++)
        {
            if (screenState == SCRL_DOWN)
            {
                textColor = 0;
                fileNo = row + p->Scrl_ofs - 1;
            }
            else
            {
                textColor = 0;
                fileNo = row + p->Scrl_ofs;
            }
            if (fileNo < 9)
            {
                Mess_work[0] = 0;
            }
            else
            {
                Mess_work[0] = (fileNo + 1) / 10 + 12;
            }
            Mess_work[1] = (fileNo + 1) % 10 + 12;
            Mess_work[2] = 0xFE;
            Mess_print(MC_LIST_NO_X, p->Scrl_cnt + (rowY = row * 20 + 56), Mess_work, MC_PROP_ATTR | MOJI_PRI_TEXT);
            Mess_work[0] = MC_DOT_CODE;
            Mess_work[1] = 0xFE;
            Mess_print(MC_LIST_DOT_X, p->Scrl_cnt + rowY, Mess_work, MOJI_PRI_TEXT);
            if (p->F_num[fileNo] < 0xF)
            {
                pSave_info = &p->Save_info[fileNo];
                if (pSave_info->Status_bak & STAT_SCENARIO_B)
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MemCardMessage(34), MC_NAME_LEN);
                        textColor = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MemCardMessage(33), MC_NAME_LEN);
                        textColor = 4;
                    }
                }
                else
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MemCardMessage(32), MC_NAME_LEN);
                        textColor = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MemCardMessage(31), MC_NAME_LEN);
                        textColor = 4;
                    }
                }
                if (pSave_info->Status_bak & STAT_EASY_MODE)
                {
                    textColor = 0;
                }
                if (pSave_info->Status_bak & STAT_SAVEGAME_EX)
                {
                    if (pSave_info->Pl_id == PLD_00)
                    {
                        Memcpy(Mess_work, MemCardMessage(37), MC_NAME_LEN);
                    }
                    else
                    {
                        Memcpy(Mess_work, MemCardMessage(38), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == PLD_0B)
                    {
                        Memcpy(Mess_work, MemCardMessage(40), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == PLD_0E)
                    {
                        Memcpy(Mess_work, MemCardMessage(39), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == PLD_10)
                    {
                        Memcpy(Mess_work, MemCardMessage(41), MC_NAME_LEN);
                    }
                    else
                    {
                        // written through pMes, not by index
                        textPtr = Mess_work;
                        textPtr += Mc_slot_ofs[pSave_info->Pl_id];
                        *textPtr += (UCHAR)pSave_info->Dummy16;
                    }
                    textColor = 1;
                }
                if (pSave_info->Pl_id == PLD_0C)
                {
                    Memcpy(Mess_work, MemCardMessage(35), MC_NAME_LEN);
                    textColor = 3;
                }
                if (pSave_info->Pl_id == PLD_0D)
                {
                    Memcpy(Mess_work, MemCardMessage(36), MC_NAME_LEN);
                    textColor = 0;
                }
                textPtr = Mess_work;
                nameLen = 0;
                while (*textPtr != 0xFE)
                {
                    textPtr++;
                    nameLen++;
                }
                // append the save count and area name, printed at MC_LIST_INFO_X
                Memcpy(&Mess_work[nameLen], MemCardMessage(42), 4);
                Mess_work[nameLen + 1] += pSave_info->Save_cnt / 10;
                Mess_work[nameLen + 2] += pSave_info->Save_cnt % 10;
                Memcpy(&Mess_work[nameLen + 4], MemCardMessage(43 + pSave_info->Save_area), 24);
                if ((screenState == SAVE_DEMO) && (row == cursor))
                {
                    typingDone = 0;
                    if (p->Input_wait == 1)
                    {
                        typingDone = (Mess_work[p->Cursor_x + 1] == 0xFE);
                    }
                    if (p->Cursor_x >= 0)
                    {
                        if ((Mess_work[p->Cursor_x] >= 0xEE && Mess_work[p->Cursor_x] <= 0xEF) || (Mess_work[p->Cursor_x] == 0xF0))
                        {
                            p->Cursor_x = p->Cursor_x + 1;
                        }
                        if (Cursor_x_old != p->Cursor_x)
                        {
                            if (Mess_work[p->Cursor_x] != 0)
                            {
                                SoundEffect(SE_BANK_ROOM, 0x22, SE_2D, NULL);
                            }
                            else
                            {
                                SoundEffect(SE_BANK_ROOM, 0x24, SE_2D, NULL);
                                p->Input_wait = 10;
                            }
                        }
                        Mess_work[p->Cursor_x + 1] = 0xFE;
                    }
                    else
                    {
                        Mess_work[0] = 0xFE;
                    }
                    if (nameLen <= p->Cursor_x)
                    {
                        Mess_print(MC_LIST_INFO_X, (p->Scrl_cnt + 56) + row * 20, &Mess_work[nameLen], MC_PROP_ATTR | MOJI_PRI_TEXT);
                    }
                    if (typingDone)
                    {
                        p->Cursor_x = -2;
                    }
                }
                else
                {
                    Mess_print(MC_LIST_INFO_X, (p->Scrl_cnt + 56) + row * 20, &Mess_work[nameLen], MC_PROP_ATTR | MOJI_PRI_TEXT);
                }
                Mess_work[nameLen] = 0xFE;
                Mess_work[nameLen + 1] = 0;
            }
            else
            {
                if (p->Total_size == 0x1E000)
                {
                    textColor = 3;
                }
                Memcpy(Mess_work, MemCardMessage(CMOJI_17), 15);
            }
            Mess_print(MC_LIST_NAME_X, (p->Scrl_cnt + 56) + row * 20, Mess_work, MOJI_COL(textColor) | (MC_PROP_ATTR | MOJI_PRI_TEXT));
        }
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 20, MemCardMessage(CMOJI_02), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 20, MemCardMessage(CMOJI_03), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        if ((screenState != ERR_MESS2) && (screenState != OVERWRITE) && (screenState != SAVE_DEMO))
        {
            Cursor_disp(MC_CURSOR_X, cursor * 0x14 + 0x38);
        }
        if ((screenState == ERR_MESS2) && ((errorCode == EMESS_2) || (errorCode == EMESS_3) || (errorCode == EMESS_7) || (errorCode == EMESS_8)))
        {
            drawMojiText(MC_MARK_X, p->Cursor_old * 0x14 + 0x38, PRINT_DARK_GREY, MOJI_PRI_FRONT, (UCHAR*)g_cursorMoji, 0);
        }
        showBackground = 1;
        if (screenState != SAVE_DEMO)
        {
            if (p->Scrl_cnt != 0)
            {
                if (gStatusScreenWork->Draw.ofs[1] == SCREEN_Y)
                {
                    AddPrim(G.pOt0 + OT_CARD_MASK, &p->Scrl_mask[0][1]);
                    AddPrim(G.pOt0 + OT_CARD_MASK, &p->Scrl_mask[1][1]);
                }
                else
                {
                    AddPrim(G.pOt0 + OT_CARD_MASK, &p->Scrl_mask[0][0]);
                    AddPrim(G.pOt0 + OT_CARD_MASK, &p->Scrl_mask[1][0]);
                }
            }
            Mess_work[0] = 0xFE;
            Mess_work[1] = 0xFE;
            p->Scrl_disp++;
            if (p->Scrl_disp > 0x1F)
            {
                p->Scrl_disp = 0;
            }
            if ((p->Scrl_disp < 0x10) || (p->Scrl_cnt != 0))
            {
                if (p->Scrl_ofs != 0)
                {
                    Mess_work[0] = MC_ARROW_UP;
                    Mess_print(MC_ARROW_X, 36, Mess_work, MOJI_PRI_TEXT);
                }
                if (p->Scrl_ofs < 10)
                {
                    Mess_work[0] = 11;
                    Mess_print(MC_ARROW_X, 156, Mess_work, MOJI_PRI_TEXT);
                }
            }
        }
        break;
    case FORMAT_CHECK:
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 20, MemCardMessage(CMOJI_02), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 20, MemCardMessage(CMOJI_03), MC_PROP_ATTR | MOJI_PRI_TEXT);
        }
        Mess_print((SHORT)Mess_center_x(CMOJI_11, MC_PROP_MODE), 64, MemCardMessage(CMOJI_11), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
        Mess_print(MC_FORMAT_X, 96, MemCardMessage(CMOJI_12), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Mess_print(MC_FORMAT_X, 120, MemCardMessage(CMOJI_13), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Cursor_disp(MC_FORMAT_X - 0x10, cursor * 0x18 + 0x60);
        Card_blink_head(screenMode);
        break;
    case USE_CARD:
        Mess_print((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE), 96, MemCardMessage(CMOJI_14), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Mess_print((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE), 120, MemCardMessage(CMOJI_15), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Cursor_disp((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE) - 0x10, cursor * 0x18 + 0x60);
        break;
    case ERR_MESS:
        if (errorCode != EMESS_4)
        {
            if (pMwork->Port == 0)
            {
                Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 20, MemCardMessage(CMOJI_02), MC_PROP_ATTR | MOJI_PRI_TEXT);
            }
            else
            {
                Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 20, MemCardMessage(CMOJI_03), MC_PROP_ATTR | MOJI_PRI_TEXT);
            }
        }
        Card_blink_head(screenMode);
        Mess_print((SHORT)Mess_center_x(errorCode + 20, MC_PROP_MODE), 96, MemCardMessage(errorCode + 20), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
        break;
    case EXIT_CHECK:
        Mess_print((SHORT)Mess_center_x(18, MC_PROP_MODE), 64, MemCardMessage(18), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
        Mess_print((SHORT)Mess_center_x(MC_EXIT_CENTRE_MESS, MC_PROP_MODE), 84, MemCardMessage(19), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
        Mess_print((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE), 116, MemCardMessage(CMOJI_09), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Mess_print((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE), 140, MemCardMessage(CMOJI_10), MC_PROP_ATTR | MOJI_PRI_TEXT);
        Cursor_disp((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE) - 0x10, cursor * 0x18 + 0x74);
        break;
    }
    if (showBackground)
    {
        p->Bg_kido += 3;
        if (p->Bg_kido > 0x1E)
        {
            p->Bg_kido = 30;
        }
    }
    else
    {
        p->Bg_kido = 0;
    }
    if (showWindow != 0)
    {
        p->Win_kido += 3;
        if (p->Win_kido > 0x1E)
        {
            p->Win_kido = 30;
        }
    }
    else
    {
        p->Win_kido = 0;
    }
    Cursor_x_old = p->Cursor_x;
    FadeAdjust(1, p->Win_kido << 7, 0, 0, 0, &p->Win_rect[0]);
    FadeAdjust(2, p->Win_kido << 7, 0, 0, 0, &p->Win_rect[1]);
    FadeAdjust(3, p->Bg_kido << 7, 0, 0, 0, &p->Bg_rect);
}

