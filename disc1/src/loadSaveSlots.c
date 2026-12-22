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

extern MWORK *gSelectMenuWork;
extern UCHAR gMemCardFindDs[];
extern UCHAR gMemCardFindBio2[];

VOID mem_cpy(VOID *arg0, VOID *arg1, s32 arg2);
VOID buildSaveSlotIndex(UCHAR *arg0);
s32 readMemoryCardFile(VOID *arg0, CHAR *arg1, s32 arg2, s32 arg3);
VOID readMemoryCardDirectory(CHAR arg0, CFILE_INFO *arg1, CHAR *arg2);
s32 checkMemoryCard(s32 arg0);
s32 checkMemoryCardFormat(s32 arg0);

#define Memcpy(d, s, n) mem_cpy((d), (s), (n))
#define Card_search(p, b, s) readMemoryCardDirectory((p), (b), (s))
#define Search_f_num(p) buildSaveSlotIndex((p))
#define Card_read(h, n, c, o) readMemoryCardFile((h), (n), (c), (o))
#define Card_check(p) checkMemoryCard((p))
#define Card_format_check(p) checkMemoryCardFormat((p))
#define MC_FIND_DS ((CHAR *)gMemCardFindDs)
#define MC_FIND_BIO2 ((CHAR *)gMemCardFindBio2)
#define pMwork gSelectMenuWork

/**
 * Reads the save-file directory of the memory card in MWORK.Port (using the Dual Shock or original
 * Bio2 identity), maps each save slot to its directory entry and copies every slot's 128-byte save
 * header into MWORK.Save_info. Returns 0 on success, 3 for an unformatted card, or the card/format
 * check status otherwise.
 */
INT loadSaveSlots(UCHAR* F_num)
{
    UINT i;
    UINT cardStatus;
    MWORK* p;

    p = pMwork;
    if (p->Ident_sel != 0)
    {
        Card_search(p->Port, &p->File_info, MC_FIND_DS);
    }
    else
    {
        Card_search(p->Port, &p->File_info, MC_FIND_BIO2);
    }
    Search_f_num(F_num);

    if (p->File_info.num != 0)
    {
        for (i = 0; i < 15; i++)
        {
            if (F_num[i] != 0xF)
            {
                if (Card_read(&p->Card[0x200], p->File_info.title[F_num[i]], 0x80, 512) != 0)
                {
                    goto Failed;
                }
                Memcpy(&p->Save_info[i], &p->Card[0x200], 128);
            }
        }
        return 0;
    }

Failed:
    cardStatus = Card_check(p->Port);
    if (cardStatus != 0)
    {
        if (cardStatus == 3)
        {
            return 3;
        }
        return Card_format_check(p->Port);
    }
    return 0;
}
