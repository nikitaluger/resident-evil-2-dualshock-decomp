
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned int ULONG;
typedef unsigned int UINT;
typedef short SHORT;
typedef int INT;
typedef int LONG;
typedef char CHAR;
typedef unsigned int BOOL;
typedef signed char SCHAR;

#define TRUE 1
#define FALSE 0

typedef struct ITEM_WORK { UCHAR Id; UCHAR Num; UCHAR Size; UCHAR dummy; } ITEM_WORK;
typedef struct EX_RECORD { USHORT Chara_no; SHORT Recorded; ULONG Time[3]; } EX_RECORD;
typedef struct EX_BATTLE { UCHAR Result_on; UCHAR Open_level; UCHAR Level; UCHAR Chara_no; EX_RECORD Rec[3]; ULONG Run_time[3]; } EX_BATTLE;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x200];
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
    UCHAR pad1[0x37C - 0x222];
    SHORT Cut_no;
    UCHAR pad2[0x386 - 0x37E];
    SHORT Sce_timer;
    UCHAR pad3[0x3B0 - 0x388];
    ULONG Common_flg[8];
    UCHAR pad4[0x598 - 0x3D0];
    ITEM_WORK Item_work[11];
    UCHAR pad5[0x6E2 - 0x5C4];
    USHORT Ex_open_level;
    UCHAR pad6[0x754 - 0x6E4];
    EX_RECORD Ex_rec[3];
    ULONG Ex_run_time[3];
    ULONG Dummy[2];
} SAVE_DATA;

typedef struct GLOBAL
{
    UCHAR pad0[0x2118];
    ULONG Padd_trg;
    USHORT Padd1;
    USHORT Padd1_trg;
    UCHAR pad_p1[0x2128 - 0x2120];
    ULONG Key_trg;
    UCHAR pad_p2[0x398C - 0x212C];
    ULONG System_flg;
    UCHAR pad1[0x399C - 0x3990];
    UCHAR Save_cursor;
    UCHAR pad2[0x39B0 - 0x399D];
    EX_BATTLE Ex_battle;
    UCHAR pad3[0x39F0 - 0x39F0];
    ULONG Status_flg;
    UCHAR pad4[0x3A0A - 0x39F4];
    UCHAR Next_cut_no;
    UCHAR pad5[0x82BC - 0x3A0B];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct RECT { SHORT x, y, w, h; } RECT;
typedef struct DR_MOVE { UCHAR b[0x18]; } DR_MOVE;
typedef struct CFILE_INFO
{
    UCHAR title[15][22];
    UCHAR num;
    ULONG total_size;
    ULONG size[15];
} CFILE_INFO;
typedef struct CFILE_INFO_S { UCHAR Pl; UCHAR Save_area; USHORT Save_cnt; } CFILE_INFO_S;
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
    struct
    {
        SAVE_DATA Save;
        UCHAR Tail[0x800 - sizeof(SAVE_DATA)];
    } Card;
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

extern GLOBAL gGpuWork;
extern MWORK *gSaveScreenWork;
extern UCHAR gCardMesData[];
extern USHORT gCardMesOfs[];
extern UCHAR D_801C42FC[];
extern UCHAR gMcSearchNameBuf[];
extern UCHAR gMcSaveSearchPatternDs[];
extern UCHAR gMcSaveSearchPatternBio2[];
extern UCHAR gMcSaveFnameDs[];
extern UCHAR gMcSaveFnameBio2[];

#define G gGpuWork
#define pMwork gSaveScreenWork
#define card_mes_data gCardMesData
#define card_mes_ofs gCardMesOfs
#define Input_wait_tbl D_801C42FC
#define MC_FIND_DS ((CHAR*)gMcSaveSearchPatternDs)
#define MC_FIND_BIO2 ((CHAR*)gMcSaveSearchPatternBio2)
#define MC_FNAME_DS ((CHAR*)gMcSaveFnameDs)
#define MC_FNAME_BIO2 ((CHAR*)gMcSaveFnameBio2)
#define MemCardMessage(Msg) (&card_mes_data[card_mes_ofs[Msg]])
#define Memcpy(d, s, n) memCopyBytes((UCHAR*)(d), (UCHAR*)(s), (n))
#define Mess_print(x, y, mes, attr) drawMessageText((x), (y), (UCHAR*)(mes), (attr))
#define Mess_center_x(msg, mode) getMessageCenterX((msg), (mode))
#define MC_LINES_X(Msg) getMessageCenterX(75, 1)
#define Cardaccess_init(mode) initMemoryCardScreen((mode))
#define Cardaccess_exit(mode) fadeScreenToStatusBg((mode))
#define Card_mess_disp(rno, mode, cursor, err) drawMemoryCardScreen((rno), (mode), (cursor), (err))
#define Wslot_check() drawMemoryCardCheckPrompt()
#define Card_poll(port) checkSaveDirSlotInfo((port))
#define Card_mess_make(mess, save, cursor) buildStatusTextRow((void*)(mess), (ULONG)(save), (UCHAR)(cursor))
#define Save_push() pushSaveData()
#define Load_pop() applySystemOptions()
#define Card_write(head, port, name, title, cap) writeMemoryCardFile((void*)(head), (UCHAR)(port), (CHAR*)(name), (CHAR*)(title), (UINT)(cap))
#define Card_read(head, name, cap, ofs) writeMemoryCardBlock((s32)(head), (s32)(name), (s32)(cap), (s32)(ofs))
#define Card_search(port, buf, pat) readMemoryCardDirectory((s32)(port), (CFILE_INFO*)(buf), (CHAR*)(pat))
#define Card_check(port) checkMemoryCard((port))
#define Card_format_check(port) checkMemoryCardFormat((port))
#define Card_format(port) formatMemoryCard((port))
#define Get_card_event() waitCardEvents()
#define Check_card(fnum) loadMemoryCardSave((UCHAR*)(fnum))
#define Flg_ck(p, x) checkBitFlag((ULONG*)(p), (x))
#define Inventory(i) (G.SaveData.Item_work[(i)])
#define Search_item_id(id) findItemSlotById((id))
#define Sort_item() compactInventoryItems()
#define memcpy16(d, s, n) copyWords16((ULONG*)(d), (ULONG*)(s), (n))
#define strcpy(d, s) func_8009880C((char*)(d), (char*)(s))
#define memcpy(d, s, n) __builtin_memcpy((d), (s), (n))
#define VSync(x) vblankTimer((x))
#define Task_sleep(x) taskSleep((x))
#define SoundEffect(bank, no, mode, pVec) soundEffect((((bank) << 24) | ((no) << 16) | ((mode) << 8)), (s32)(pVec))
#define AddPrim(ot, p) addPrimitive((void*)(ot), (void*)(p))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), ((r) | ((g) << 8) | ((b) << 16)), (void*)(rect))

#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define MOJI_PRI_TEXT 2
#define MOJI_COL(c) ((c) << 4)
#define MOJI_PROPORTIONAL (1 << 14)
#define PRINT_GREEN 1
#define MC_PROP_MODE 1
#define MC_PROP_ATTR MOJI_PROPORTIONAL
#define MC_SAVE_ENTRY SAVE_MESS
#define MC_NAME_LEN 14
#define MC_DOT_CODE 1
#define MC_YESNO_X 139
#define MC_YESNO_CURSOR_X 123
#define MC_ARROW_X 153
#define MC_ARROW_UP 0x9C
#define MC_LIST_NO_X ((104 - (SHORT)getMessageWidth(34)) / 2 + 2)
#define MC_LIST_DOT_X ((104 - (SHORT)getMessageWidth(34)) / 2 + 25)
#define MC_LIST_NAME_X ((104 - (SHORT)getMessageWidth(34)) / 2 + 37)
#define MC_LIST_INFO_X ((104 - (SHORT)Mess_center_x(34, 1)) / 2 + 37 + (SHORT)getMessageWidth(34))
#define MC_CURSOR_X ((104 - (SHORT)getMessageWidth(34)) / 2 - 7)
#define MC_MARK_X MC_CURSOR_X
#define MC_FORMAT_X ((SHORT)Mess_center_x(CMOJI_13, 1))
#define MC_IDENT_MESS 70
#define MC_IDENT_HEAD_X (-19)
#define MC_IDENT_ITEM_X (-5)
#define MC_IDENT_CURSOR_X (-33)
#define MC_IDENT_ATTR (MOJI_PROPORTIONAL | MOJI_PRI_TEXT)
#define MC_BLINK 0

#define SYS_TOFU_SURVIVOR (1UL << 0)
#define SYS_4TH_SURVIVOR (1UL << 3)
#define SYS_MEM_CARD (1UL << 10)
#define SYS_ENDING (1UL << 21)
#define SYS_EX_BATTLE (1UL << 24)
#define STAT_SAVEGAME_EX (1UL << 14)
#define ITEM_00 0
#define ITEM_30 30
#define PLD_0C 0x0C
#define PLD_0D 0x0D
#define COMMON_FLG_254 254
#define PAD_START 0x0800
#define PAD_UP 0x1000
#define PAD_DOWN 0x4000
#define KEY_CONFIRM 0x1000
#define KEY_CANCEL 0x2000
#define SE_BANK_CORE 4
#define SOUND_CORE_CURSOR 4
#define SOUND_CORE_CANCEL 5
#define SOUND_CORE_CONFIRM 6
#define SE_2D 0
#define KeyPress(mask) (G.Key_trg & (mask))
#define KeyPressPad1(mask) (G.Padd1 & (mask))
#define KeyTrgPad(mask) (G.Padd_trg & (mask))
#define KeyTrgPad1(mask) (G.Padd1_trg & (mask))
#define CARD_FILE_SIZE 0x800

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
void initMemoryCardScreen(s32);
void fadeScreenToStatusBg(s32);
void drawMemoryCardScreen(s32, s32, UINT, s32);
s32 drawMemoryCardCheckPrompt(void);
s32 checkSaveDirSlotInfo(s32);
void buildStatusTextRow(void*, ULONG, UCHAR);
void pushSaveData(void);
void applySystemOptions(void);
s32 writeMemoryCardFile(void*, UCHAR, CHAR*, CHAR*, UINT);
s32 writeMemoryCardBlock(s32, s32, s32, s32);
void readMemoryCardDirectory(s32, CFILE_INFO*, CHAR*);
s32 checkMemoryCard(s32);
s32 checkMemoryCardFormat(s32);
s32 formatMemoryCard(s32);
s32 waitCardEvents(void);
s32 loadMemoryCardSave(UCHAR*);
s32 findItemSlotById(s32);
void compactInventoryItems(void);
ULONG checkBitFlag(ULONG*, ULONG);
void copyWords16(ULONG*, ULONG*, s32);
char *func_8009880C(char*, char*);
s32 taskSleep(s32);
s32 vblankTimer(s32);
s32 soundEffect(s32, s32);
void addPrimitive(void*, void*);
void fadeAdjust(s32, s32, s32, void*);
/**
 * Memory-card save/load screen task. It drives the slot and file selection menus, card checking and
 * formatting, then writes or reads the selected save block and shows the matching messages.
 */
VOID runMemoryCardScreen(VOID)
{
    register UCHAR Rno;       // menu state (SLOT_CHECK..IDENT_SEL)
    CHAR rpt_cnt;             // up/down auto-repeat countdown
    register UCHAR blink_cnt; // cursor blink counter, 0-0x1F
    register MWORK* pMc;      // alias of pMwork
    register UCHAR err_code;  // EMESS_* number for ERR_MESS and ERR_MESS2; card check result before that
    CFILE_INFO File_info;     // file listing for the save file search
    register UCHAR cursor;    // highlighted row
    UCHAR cursor_max;         // last valid cursor row
    UCHAR cursor_prev;        // cursor of the previous frame, restarts the blink on change
    CHAR Card_mess[72];       // save title built by Card_mess_make
    UCHAR item_bak[48];       // item work backup, restored if the card write fails
    UCHAR equip_bak;          // Equip_no backup, restored if the card write fails
    UCHAR Mode;               // 0 = save, 1 = load
    UCHAR i;                  // title clear loop counter
    UCHAR sel_cursor;         // row confirmed in FILE_SEL
    CHAR title_bak[24];       // selected file name before it is rewritten, never read
    SAVE_BLOCK* pSave_info;   // save block of the slot picked for loading
    BOOL ready;               // Card_poll result
    INT i_tmp;                // message X origin, then card event / VSync count
    UINT res;                 // card access result
    register ULONG X;         // System_flg with SYS_TOFU_SURVIVOR cleared (LOAD2)

    Rno = SLOT_CHECK;
    blink_cnt = 0;
    pMc = pMwork;
    cursor = 0;
    Mode = (G.System_flg >> 10) & 1;
    G.System_flg &= ~SYS_MEM_CARD;
    Cardaccess_init(Mode);
    pMc->Pad_stop = 1;
    pMc->Card_err_flg = 0;
    pMc->Card_ready = 0;
    do
    {
        pMc->Card_poll_req = 0;
        if (pMc->Pad_stop == 0)
        {
            if (KeyTrgPad1(PAD_UP | PAD_DOWN))
            {
                rpt_cnt = 6;
            }
            else
            {
                if (rpt_cnt != 0)
                {
                    goto rpt_dec;
                }
                rpt_cnt = 2;
            }
            if (Rno == SEL_SLOT)
            {
                if (KeyPressPad1(PAD_UP))
                {
                    blink_cnt = 0;
                    cursor--;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                if (KeyPressPad1(PAD_DOWN))
                {
                    blink_cnt = 0;
                    cursor++;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                if ((SCHAR)cursor < 0)
                {
                    cursor = cursor_max;
                }
                if (cursor_max < cursor)
                {
                    cursor = 0;
                }
            }
            else
            {
                if (Rno == FILE_SEL)
                {
                    if (KeyPressPad1(PAD_UP) && (cursor == 0))
                    {
                        if (pMc->Scrl_ofs != 0)
                        {
                            Rno = SCRL_UP;
                            blink_cnt = 0;
                            pMc->Scrl_ofs--;
                            pMc->Scrl_cnt = -20;
                            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                            goto cursor_range;
                        }
                        if (KeyTrgPad1(PAD_UP))
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 4;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 10;
                            pMc->Pad_stop = 1;
                            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                            goto cursor_range;
                        }
                    }
                    if (KeyPressPad1(PAD_DOWN) && (cursor == 4))
                    {
                        if (pMc->Scrl_ofs < 10)
                        {
                            pMc->Scrl_ofs++;
                            Rno = SCRL_DOWN;
                            blink_cnt = 0;
                            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                            goto cursor_range;
                        }
                        if (KeyTrgPad1(PAD_DOWN))
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 0;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 0;
                            pMc->Pad_stop = 1;
                            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                            goto cursor_range;
                        }
                    }
                }
                if (KeyPressPad1(PAD_UP) && (cursor != 0))
                {
                    blink_cnt = 0;
                    cursor--;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
                if (KeyPressPad1(PAD_DOWN) && (cursor < cursor_max))
                {
                    blink_cnt = 0;
                    cursor++;
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                }
            }
cursor_range:
            if ((cursor_max != 0) && (cursor_max < cursor))
            {
                cursor = cursor_max;
            }
            pMc->Cdisp = 0;
            goto pad_done;
rpt_dec:
            rpt_cnt--;
        }
pad_done:
        if (cursor != cursor_prev)
        {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        pMc->Cdisp = (CHAR)(blink_cnt >> 4);
        cursor_prev = cursor;
        switch (Rno)
        {
        case SLOT_CHECK:
            {
                ULONG X; // Wslot_check result: bit 0 = slot 1 failed, bit 1 = slot 2 failed
                X = Wslot_check();
                if (X == 1 || X == 2)
                {
                    pMc->Port = X & 1;
                    if (pMc->Win_show_flg != 0)
                    {
                        cursor = 0;
                        blink_cnt = 0;
                        Rno = IDENT_SEL;
                        break;
                    }
                    Rno = NOW_CHECKING;
                    break;
                }
                if (X == 3)
                {
                    pMc->Port = 0;
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                }
            }
            Rno = SEL_SLOT;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            cursor = 0;
            break;
        case USE_CARD:
            cursor_max = 1;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                if (cursor == 1)
                {
                    goto cancel_snd;
                }
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                Rno = SLOT_CHECK;
                cursor = 0;
                pMc->Pad_stop = cursor_max;
            }
            else if (KeyPress(KEY_CANCEL))
            {
                goto cancel_snd;
            }
            break;
        case SEL_SLOT:
            cursor_max = 2;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                if (cursor == 2)
                {
                    goto cancel_snd;
                }
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                pMc->Port = cursor;
                pMc->Pad_stop = 1;
                if (pMc->Win_show_flg != 0)
                {
                    cursor = 0;
                    blink_cnt = 0;
                    Rno = IDENT_SEL;
                }
                else
                {
                    Rno = NOW_CHECKING;
                }
            }
            else if (KeyPress(KEY_CANCEL))
            {
                goto cancel_snd;
            }
            break;
        case ERR_MESS:
            cursor_max = 0;
            cursor = 0;
            if (err_code >= EMESS_2 && err_code <= EMESS_3)
            {
                pMc->Sel_active_flg = TRUE;
            }
            if (KeyPress(KEY_CONFIRM | KEY_CANCEL) || KeyTrgPad(PAD_START))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                Rno = USE_CARD;
                pMc->Pad_stop = 0;
                pMc->Scrl_cnt = 0;
                pMc->Scrl_ofs = 0;
                pMc->Sel_active_flg = FALSE;
                break;
            }
            break;
        case CHECK_WAIT:
            Rno = NOW_CHECKING;
            break;
        case NOW_CHECKING:
            i_tmp = MC_LINES_X(CMOJI_07);
            Mess_print((INT)(SHORT)i_tmp, 178, MemCardMessage(CMOJI_07), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Rno = CARD_CHECK;
            i_tmp = MC_LINES_X(CMOJI_07);
            Mess_print((INT)(SHORT)i_tmp, 192, MemCardMessage(75), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Task_sleep(1);
            break;
        case CARD_CHECK:
            cursor_max = 5;
            pMc->Pad_stop = 0;
            err_code = Card_check(pMc->Port);
            if (err_code != 0)
            {
                switch (err_code)
                {
                case 1:
                case 2:
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = EMESS_1;
                    break;
                }
            }
            else
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 0)
                {
                    err_code = Check_card(pMc->F_num);
                    Card_search(pMc->Port, &File_info, (CHAR*)gMcSearchNameBuf);
                    pMc->Total_size = File_info.total_size;
                }
                switch (err_code)
                {
                case 1:
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                case 0:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        if (pMc->File_info.num == 0)
                        {
                            err_code = EMESS_3;
                            break;
                        }
                    }
                    if (Mode == 0)
                    {
                        if (pMc->File_info.num == 0)
                        {
                            Rno = ERR_MESS;
                            if (pMc->Total_size == 0x1E000)
                            {
                                err_code = EMESS_2;
                                break;
                            }
                        }
                    }
                    blink_cnt = 0;
                    cursor = G.Save_cursor & 0xF;
                    Rno = FILE_SEL;
                    pMc->Scrl_ofs = G.Save_cursor >> 4;
                    break;
                case 2:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        err_code = EMESS_9;
                    }
                    else
                    {
                        cursor = 1;
                        Rno = FORMAT_CHECK;
                    }
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = EMESS_1;
                    break;
                }
            }
            break;
        case FILE_SEL:
            cursor_max = 4;
            pMc->Sel_active_flg = TRUE;
            G.Save_cursor = cursor | pMc->Scrl_ofs << 4;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                sel_cursor = cursor;
                if (pMwork->Ident_sel != 0)
                {
                    Card_search(pMc->Port, &File_info, MC_FIND_DS);
                }
                else
                {
                    Card_search(pMc->Port, &File_info, MC_FIND_BIO2);
                }
                if (File_info.num == 0)
                {
                    VSync(0);
                    err_code = Card_check(pMc->Port);
                    if (err_code != 0)
                    {
                        Rno = ERR_MESS;
                        err_code = EMESS_4;
                        pMc->Sel_active_flg = FALSE;
                        break;
                    }
                }
                Rno = READY;
                pMc->Pad_stop = 1;
                pMc->Sel_active_flg = FALSE;
                break;
            }
            else if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                blink_cnt = 0;
                if (pMc->Win_show_flg != 0)
                {
                    cursor = pMc->Ident_sel;
                    Rno = IDENT_SEL;
                }
                else
                {
                    Rno = OTHER_SLOT;
                }
                pMc->Sel_active_flg = FALSE;
                break;
            }
            else
            {
                ready = Card_poll(pMc->Port);
                if (ready == 0)
                {
                    break;
                }
                Rno = ERR_MESS;
                err_code = EMESS_4;
                pMc->Port = 0;
                pMc->Sel_active_flg = FALSE;
                break;
            }
            break;
        case READY:
            cursor = sel_cursor;
            if (Mode == 0)
            {
                strcpy(title_bak, File_info.title[cursor + pMc->Scrl_ofs]);
                i = 0;
                do
                {
                    File_info.title[cursor + pMc->Scrl_ofs][i] = 0;
                    i++;
                } while (i < 0x16);
                if (pMwork->Ident_sel != 0)
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], MC_FNAME_DS, 15);
                }
                else
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], MC_FNAME_BIO2, 15);
                }
                File_info.title[cursor + pMc->Scrl_ofs][12] += (cursor + pMc->Scrl_ofs) / 10;
                File_info.title[cursor + pMc->Scrl_ofs][13] += (cursor + pMc->Scrl_ofs) % 10;
                File_info.title[cursor + pMc->Scrl_ofs][14] = 0;
                Rno = OVERWRITE;
                if (pMc->F_num[cursor + pMc->Scrl_ofs] < 0xF)
                {
                    pMc->Cursor_old = cursor;
                    cursor = 1;
                    pMc->Pad_stop = 0;
                }
                else
                {
                    Rno = MC_SAVE_ENTRY;
                    if (pMc->Total_size == 0x1E000)
                    {
                        err_code = EMESS_2;
                        Rno = ERR_MESS2;
                        pMc->Cursor_old = cursor;
                    }
                }
                break;
            }
            if (pMc->F_num[cursor + pMc->Scrl_ofs] == 15)
            {
                err_code = EMESS_3;
                Rno = ERR_MESS2;
                pMc->Pad_stop = 0;
                pMc->Cursor_old = cursor;
                break;
            }
            pSave_info = (SAVE_BLOCK*)((UCHAR*)pMc->Save_info + (cursor + pMc->Scrl_ofs) * 0x80);
            if (SysFlag(SYS_EX_BATTLE))
            {
                if ((pSave_info->Status_bak & STAT_SAVEGAME_EX) == 0)
                {
                    Rno = ERR_MESS2;
                    err_code = EMESS_10;
                    pMc->Pad_stop = 0;
                    pMc->Cursor_old = cursor;
                    break;
                }
            }
            else if (((pSave_info->Status_bak & STAT_SAVEGAME_EX) == 0) && (pSave_info->Pl_id < PLD_0C || pSave_info->Pl_id > PLD_0D) && ((pSave_info->Pl_id & 1) == 0))
            {
                Rno = ERR_MESS2;
                err_code = EMESS_8;
                pMc->Pad_stop = 0;
                pMc->Cursor_old = cursor;
                break;
            }
            i_tmp = MC_LINES_X(CMOJI_16);
            Mess_print((INT)(SHORT)i_tmp, 186, MemCardMessage(CMOJI_16), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Rno = LOAD;
            i_tmp = MC_LINES_X(CMOJI_16);
            Mess_print((INT)(SHORT)i_tmp, 202, MemCardMessage(75), MC_PROP_ATTR | MOJI_PRI_TEXT);
            break;
        case SAVE_MESS:
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 178, MemCardMessage(74), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Rno = SAVE_MESS2;
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 192, MemCardMessage(75), MC_PROP_ATTR | MOJI_PRI_TEXT);
            break;
        case SAVE_MESS2:
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 178, MemCardMessage(74), MC_PROP_ATTR | MOJI_PRI_TEXT);
            Rno = SAVE;
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 192, MemCardMessage(75), MC_PROP_ATTR | MOJI_PRI_TEXT);
            break;
        case SAVE:
            {
                LONG item_idx; // inventory slot of the ink ribbon

                Memcpy(item_bak, G.SaveData.Item_work, 44);
                equip_bak = G.SaveData.Equip_no;
                item_idx = Search_item_id(ITEM_30);
                cursor = sel_cursor;
                if (!--Inventory(item_idx).Num)
                {
                    Inventory(item_idx).Id = ITEM_00;
                    Inventory(item_idx).Size = 0;
                    Sort_item();
                }
            }
            G.SaveData.Save_cnt++;
            Save_push();
            Memcpy(&pMc->Save_info[cursor + pMc->Scrl_ofs], &G.SaveData.Game_play_time, 128);
            Card_mess_make(Card_mess, (ULONG)&G.SaveData, cursor + pMc->Scrl_ofs);
            err_code = Card_write(&G.SaveData, pMc->Port, ((CHAR*)File_info.title) + (cursor + pMc->Scrl_ofs) * 0x16, Card_mess, CARD_FILE_SIZE);
            if (err_code != 0)
            {
                G.SaveData.Save_cnt--;
                Memcpy(G.SaveData.Item_work, item_bak, 44);
                G.SaveData.Equip_no = equip_bak;
                err_code = EMESS_5;
                Rno = ERR_MESS;
                pMc->Pad_stop = 0;
                break;
            }
            pMc->F_num[cursor + pMc->Scrl_ofs] = 0;
            pMc->Cursor_x = -1;
            pMc->Wait_cnt = 0;
            Rno = SAVE_DEMO;
            pMc->Input_wait = Input_wait_tbl[0] >> 1;
        case SAVE_DEMO:
            pMc->Input_wait--;
            if (pMc->Input_wait == 0)
            {
                pMc->Cursor_x++;
                if ((SCHAR)pMc->Cursor_x < 0)
                {
                    goto exit_card;
                }
                pMc->Wait_cnt++;
                pMc->Input_wait = Input_wait_tbl[pMc->Wait_cnt] >> 1;
            }
            break;
        case LOAD:
            Rno = LOAD2;
            break;
        case LOAD2:
            cursor = sel_cursor;
            res = Card_read(&pMc->Card.Save, pMc->File_info.title[pMc->F_num[cursor + pMc->Scrl_ofs]], CARD_FILE_SIZE, 0);
            if ((res & 0xFF) != 0)
            {
                err_code = EMESS_6;
                Rno = ERR_MESS2;
                pMc->Cursor_old = cursor;
                pMc->Pad_stop = 0;
                break;
            }
            memcpy16((ULONG*)&G.SaveData, (ULONG*)&pMc->Card.Save, sizeof(SAVE_DATA));
            if (G.SaveData.Pl_id == PLD_0C || G.SaveData.Pl_id == PLD_0D)
            {
                X = G.System_flg & ~SYS_TOFU_SURVIVOR;
                G.System_flg = X | SYS_4TH_SURVIVOR;
                G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
                err_code = 1;
                if (G.SaveData.Pl_id == PLD_0D)
                {
                    G.System_flg = X | SYS_TOFU_SURVIVOR | SYS_4TH_SURVIVOR;
                }
            }
            else
            {
                G.Status_flg = G.SaveData.Status_bak;
                if ((G.SaveData.Status_bak & STAT_SAVEGAME_EX) != 0)
                {
                    G.Ex_battle.Chara_no = G.SaveData.Pl_id;
                    G.Ex_battle.Open_level = (UCHAR)G.SaveData.Ex_open_level;
                    G.Ex_battle.Level = (UCHAR)G.SaveData.Sce_timer;
                    Memcpy(G.Ex_battle.Rec, G.SaveData.Ex_rec, 60);
                }
                if (!SysFlag(SYS_EX_BATTLE))
                {
                    if (!StatFlag(STAT_SAVEGAME_EX))
                    {
                        goto load_pop_exit;
                    }
                }
                else if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_254) != 0)
                {
                    goto load_pop_exit;
                }
                G.System_flg |= SYS_EX_BATTLE;
                G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
                err_code = 1;
            }
            goto exit_check;
load_pop_exit:
            Load_pop();
            goto exit_card;
        case FORMAT_CHECK:
            cursor_max = 1;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                if (cursor != 0)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                    cursor = 0;
                    Rno = USE_CARD;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                    Rno = FORMAT;
                }
                break;
            }
            if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                Rno = SLOT_CHECK;
                cursor = 0;
                pMc->Pad_stop = cursor_max;
            }
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case FORMAT:
            res = Card_check(pMc->Port);
            if ((res & 0xFF) == 0)
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 2)
                {
                    res = Card_format(pMc->Port);
                    if (res == 0)
                    {
                        Rno = NOW_CHECKING;
                        G.Save_cursor = 0;
                        pMc->Pad_stop = 1;
                        break;
                    }
                }
                err_code = EMESS_0;
                Rno = ERR_MESS;
            }
            else
            {
                err_code = (UINT)((res & 0xFF) == 1) << 2;
                cursor = 0;
                Rno = ERR_MESS;
            }
            break;
        case ERR_MESS2:
            cursor = 0;
            cursor_max = 0;
            if (KeyPress(KEY_CONFIRM | KEY_CANCEL) || KeyTrgPad(PAD_START))
            {
                pMc->Pad_stop = 0;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                Rno = FILE_SEL;
                if (err_code == EMESS_2)
                {
                    Rno = USE_CARD;
                    pMc->Scrl_cnt = 0;
                    pMc->Scrl_ofs = 0;
                }
                else
                {
                    cursor_max = pMc->Cursor_old;
                    cursor = cursor_max;
                    blink_cnt = 0;
                }
            }
            i_tmp = Mess_center_x(err_code + 20, MC_PROP_MODE);
            Mess_print((INT)(SHORT)i_tmp, 196, MemCardMessage(20 + err_code), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI_TEXT);
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case OVERWRITE:
            cursor_max = 1;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                if (cursor == 0)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                    blink_cnt = 0;
                    pMc->Pad_stop = cursor_max;
                    Rno = MC_SAVE_ENTRY;
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                    Rno = FILE_SEL;
                    blink_cnt = 0;
                }
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
                break;
            }
            if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                Rno = FILE_SEL;
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
                blink_cnt = 0;
            }
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case SCRL_UP:
            pMc->Scrl_cnt += 20;
            if (pMc->Scrl_cnt == 0)
            {
                Rno = FILE_SEL;
                blink_cnt = 0;
            }
            break;
        case SCRL_DOWN:
            pMc->Scrl_cnt -= 20;
            if (pMc->Scrl_cnt == -20)
            {
                pMc->Scrl_cnt = 0;
                Rno = FILE_SEL;
                blink_cnt = 0;
            }
            break;
        case PAGE_CHANGE:
            Rno = FILE_SEL;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            break;
        case OTHER_SLOT:
            // the other slot (Port ^ 1) is fine: back to SLOT_CHECK, else leave
            res = Card_check(pMc->Port ^ 1);
            if (res != 0)
            {
                cursor = 0;
                goto card_chk_err;
            }
            cursor = 0;
            Rno = SLOT_CHECK;
            break;
        case EXIT_CHECK:
            cursor_max = 1;
            if (KeyPress(KEY_CONFIRM))
            {
                res = cursor;
                cursor = 0;
                if (res == 0)
                {
                    goto exit_snd;
                }
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                Rno = SLOT_CHECK;
            }
            if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                Rno = SLOT_CHECK;
            }
            break;
        case IDENT_SEL:
            pMc->Pad_stop = 0;
            cursor_max = 1;
            if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                pMc->Ident_sel = cursor;
                Rno = NOW_CHECKING;
                pMc->Pad_stop = cursor_max;
            }
            else if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                Rno = OTHER_SLOT;
                blink_cnt = 0;
                pMc->Sel_active_flg = FALSE;
            }
        }
disp:
        Card_mess_disp(Rno, Mode, cursor, err_code);
        pMc->Card_ready = 0;
        if (pMc->Card_poll_req != 0)
        {
            i_tmp = Get_card_event();
            if (i_tmp == 1)
            {
                pMc->Card_ready = 1;
            }
            do
            {
                i_tmp = VSync(1);
            } while (i_tmp < 300);
        }
        Task_sleep(1);
    } while (1);
cancel_snd:
    if (pMc->Card_err_flg == 0)
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
    }
exit_check:
    if ((Mode != 0) || !SysFlag(SYS_ENDING))
    {
        goto exit_mode_ck;
    }
    Rno = EXIT_CHECK;
    cursor = 1;
    goto disp;
card_chk_err:
    pMc->Card_err_flg = 1;
    goto cancel_snd;
exit_snd:
    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
    goto exit_card;
exit_mode_ck:
    if (Mode == 1)
    {
        G.System_flg |= SYS_MEM_CARD;
    }
exit_card:
    Cardaccess_exit(Mode);
}
