#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef char CHAR;
typedef signed char SCHAR;
typedef int INT;
typedef unsigned int UINT;

typedef struct CFILE_INFO
{
    UCHAR title[15][22];
    UCHAR num;
    ULONG total_size;
    ULONG size[15];
} CFILE_INFO;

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
    UCHAR Bg_rect[8];
    CFILE_INFO File_info;
    UCHAR File_info_s[15][4];
    UCHAR Card[0x1F4 + 0x860 - 0x1F4];
    UCHAR Save_info[15][0x80];
    UCHAR Ident_sel;
} MWORK;

extern MWORK *gSaveScreenWork;
extern UCHAR gMcSaveSearchPatternDs[];
extern UCHAR gMcSaveSearchPatternBio2[];

VOID memCopyBytes(VOID *arg0, VOID *arg1, s32 arg2);
VOID buildSaveSlotMap(UCHAR *arg0);
s32 writeMemoryCardBlock(VOID *arg0, CHAR *arg1, s32 arg2, s32 arg3);
VOID readMemoryCardDirectory(CHAR arg0, CFILE_INFO *arg1, CHAR *arg2);
s32 checkMemoryCard(s32 arg0);
s32 checkMemoryCardFormat(s32 arg0);

#define Memcpy(d, s, n) memCopyBytes((d), (s), (n))
#define Card_search(p, b, s) readMemoryCardDirectory((p), (b), (s))
#define Search_f_num(p) buildSaveSlotMap((p))
#define Card_read(h, n, c, o) writeMemoryCardBlock((h), (n), (c), (o))
#define Card_check(p) checkMemoryCard((p))
#define Card_format_check(p) checkMemoryCardFormat((p))
#define MC_FIND_DS ((CHAR *)gMcSaveSearchPatternDs)
#define MC_FIND_BIO2 ((CHAR *)gMcSaveSearchPatternBio2)
#define pMwork gSaveScreenWork

/** Loads the save data of the selected memory card into the save info buffer.
 *  0 on success, 3 if the directory is unreadable, otherwise the card format check result. */
INT loadMemoryCardSave(UCHAR* file_ids)
{
    UINT slot_idx;
    UINT card_status;
    MWORK* pWork;

    pWork = pMwork;
    if (pWork->Ident_sel != 0)
    {
        Card_search(pWork->Port, &pWork->File_info, MC_FIND_DS);
    }
    else
    {
        Card_search(pWork->Port, &pWork->File_info, MC_FIND_BIO2);
    }
    Search_f_num(file_ids);

    if (pWork->File_info.num != 0)
    {
        for (slot_idx = 0; slot_idx < 15; slot_idx++)
        {
            if (file_ids[slot_idx] != 0xF)
            {
                if (Card_read(&pWork->Card[0x200], pWork->File_info.title[file_ids[slot_idx]], 0x80, 512) != 0)
                {
                    goto Failed;
                }
                Memcpy(&pWork->Save_info[slot_idx], &pWork->Card[0x200], 128);
            }
        }
        return 0;
    }

Failed:
    card_status = Card_check(pWork->Port);
    if (card_status != 0)
    {
        if (card_status == 3)
        {
            return 3;
        }
        return Card_format_check(pWork->Port);
    }
    return 0;
}
