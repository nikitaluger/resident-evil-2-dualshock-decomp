/* identical to func_80030844 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { ULONG tag; UCHAR pad[8]; } DR_MODE;
typedef struct { ULONG tag; UCHAR r0,g0,b0,code; USHORT x0,y0; UCHAR u0,v0; USHORT clut; USHORT w,h; } SPRT;
typedef struct { ULONG tag; UCHAR r0,g0,b0,code; USHORT x0,y0; UCHAR u0,v0,w,h; } SPRT_8;
typedef struct MOJIDISP
{
    DR_MODE Moji_mode[2][16];
    SPRT Prim_sprt[2][256];
    SPRT_8 Prim_sprt_8[2][384];
    SPRT* pSprt_keep;
    SPRT_8* pSprt_8_keep;
    UCHAR Moji_buff[768];
    UCHAR* pBuff_ptr;
    UCHAR Mess_flg;
    UCHAR Mess_r_no0;
    UCHAR Mess_type;
    UCHAR Mess_item;
    UCHAR Mess_wait;
    SCHAR Mess_time;
    UCHAR Mcol_init;
    UCHAR Mcol_next;
    UCHAR* Mess_top;
    UCHAR* Mess_end;
    UCHAR* Mess_svp;
    USHORT Mess_pos_x;
    USHORT Mess_pos_y;
    USHORT Pos_x_def;
    USHORT Pos_y_def;
    USHORT Mess_attr;
    SCHAR Timer;
    UCHAR dummy0;
    ULONG Stop_keep;
    ULONG Stop_data;
} MOJIDISP;
typedef struct BRANCH_TBL
{
    UCHAR Select_num;
    UCHAR Mess_ofs;
    UCHAR Skip_size;
    UCHAR Home_pos;
    USHORT Str_no;
} BRANCH_TBL;
typedef LONG (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR* pPtr, ...);
extern MOJIDISP D_800E2AB0;
#define Moji D_800E2AB0
typedef struct
{
    UCHAR pad0[0x2124];
    ULONG Key;
    ULONG Key_trg;
    UCHAR pad1[0x39F4-0x212C];
    ULONG Stop_flg;
} GLOBAL_S;
extern GLOBAL_S gGpuWork;
#define G gGpuWork
extern UCHAR gStatusScreenBgFlag;
extern UCHAR gBranchMsgText[220];
extern USHORT gBranchMsgOfs[42];
extern UCHAR D_80010A40[4];
#define MojiSelStr D_80010A40
#define Main_Vloop gStatusScreenBgFlag
#define KeyPress(mask) (G.Key_trg & (mask))
#define G_Key G.Key
#define G_Stop_flg G.Stop_flg
#define KEY_CONFIRM 0x1000
#define KEY_NEXT 0x0800
#define KEY_PREV 0x0400
#define KEY_ALL 0xFFFF
#define MOJI_CELL_W 14
#define MOJI_PROPORTIONAL (1 << 14)
#define MOJI_PRI_FRONT 0
#define MOJI_PRI_MESSAGE 3
#define MESS_CHOICE 0x0F
#define MESS_ON (1 << 7)
#define MESS_ATTR_SEL_SE (1 << 13)
#define BRANCH_NO_MASK 0x0F
#define BRANCH_SE (1 << 6)
#define BRANCH_SE_NOT_FIRST (1 << 5)
#define BRANCH_AT_TEXT_END (1 << 7)
#define PRINT_GREY 0
#define SE_BANK_CORE 4
#define SOUND_CORE_CURSOR 0x04
#define SOUND_CORE_CANCEL 0x05
#define SOUND_CORE_CONFIRM 0x06
#define SE_2D 0
#define SE_BANK(bank) ((bank) << 24)
#define SE_NO(no) ((no) << 16)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SoundEffect(bank, no, mode, pVec) soundEffect(SE_STAD(bank, no, mode), pVec)
#define BranchMessage(Msg) (&gBranchMsgText[gBranchMsgOfs[Msg]])
#define BRANCH_STR(idx, i, mode) ((idx) + (i) * 2 + (mode))
#define pMessageFlag(mask) (pMoji->Mess_flg & (mask))
LONG drawMojiText();
void drawMessageText();
INT soundEffect(ULONG bits, void* pVec);
/**
 * Draws and updates the branch (choice) message menu: handles cursor movement and confirmation, plays
 * the matching sound effects, blinks the selection cursor and renders each option string. Called from
 * UpdateMessageState with the branch table, display flags and text mode.
 */
VOID updateBranchMessage(MOJIDISP* pMoji, BRANCH_TBL* pBtbl, ULONG Flg, ULONG Mode)
{
    register ULONG D0;     // Mess_time after the decrement; its low bits blink the cursor
    register ULONG i;      // option index
    auto ULONG M_ofs;      // x of the first option without BRANCH_AT_TEXT_END
    register ULONG Num;    // number of options
    register ULONG Skip;   // x distance between options
    auto ULONG Pos_x;      // x of the first option with BRANCH_AT_TEXT_END (Mess_pos_x)
    auto ULONG Pos_y;      // y of the options with BRANCH_AT_TEXT_END (Mess_pos_y)
    register ULONG Sel_no; // highlighted option, kept in Mess_flg under MESS_CHOICE
    ULONG Se_no;           // sound effect played on confirm
    ULONG Str_idx;         // base index into branch_ofs (Str_no * 2)

    Num = pBtbl->Select_num;
    Skip = pBtbl->Skip_size;
    M_ofs = pBtbl->Mess_ofs;
    Pos_x = pMoji->Mess_pos_x;
    Sel_no = pMessageFlag(MESS_CHOICE);
    Pos_y = pMoji->Mess_pos_y;
    if (pMoji->Timer != 0)
    {
        pMoji->Timer--;
    }
    if (KeyPress(KEY_CONFIRM))
    {
        if (pMoji->Timer == 0)
        {
            G_Key = KEY_ALL;
            pMoji->Mess_flg &= ~MESS_ON;
            G_Stop_flg = pMoji->Stop_keep;
            if (((pMoji->Mess_attr & MESS_ATTR_SEL_SE) == 0) && ((Flg & (BRANCH_SE | BRANCH_SE_NOT_FIRST)) == 0))
            {
                return;
            }
            if (pMessageFlag(MESS_CHOICE))
            {
                Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D);
                if (pMessageFlag(MESS_CHOICE) != 1)
                {
                    Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D);
                }
            }
            else
            {
                Se_no = SE_STAD(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D);
                if ((Flg & BRANCH_SE_NOT_FIRST) != 0)
                {
                    return;
                }
            }
            soundEffect(Se_no, NULL);
            return;
        }
    }
    else
    {
        if (KeyPress(KEY_NEXT))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            if (Num - 1 == Sel_no)
            {
                Sel_no = 0;
            }
            else
            {
                Sel_no++;
            }
            pMoji->Mess_time = 0;
        }
        if (KeyPress(KEY_PREV))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            if (Sel_no == 0)
            {
                Sel_no = Num - 1;
            }
            else
            {
                Sel_no--;
            }
            pMoji->Mess_time = 0;
        }
    }
    D0 = pMoji->Mess_time = pMoji->Mess_time - 1;
    if (((Main_Vloop == 0) && ((D0 & 0x30) != 0)) || ((Main_Vloop != 0) && ((D0 & 0x18) != 0)))
    {
        if ((Flg & BRANCH_AT_TEXT_END) != 0)
        {
            ((PRINT14_VA)drawMojiText)(Pos_x - MOJI_CELL_W + Skip * Sel_no, Pos_y, PRINT_GREY, MOJI_PRI_FRONT, MojiSelStr, 0);
        }
        else
        {
            ((PRINT14_VA)drawMojiText)(M_ofs - MOJI_CELL_W + Skip * Sel_no, pMoji->Pos_y_def + 16, PRINT_GREY, MOJI_PRI_FRONT, MojiSelStr, 0);
        }
    }
#ifdef LOCALE_TEX_PAL
    Str_idx = pBtbl->Str_no;
#else
    Str_idx = pBtbl->Str_no << 1;
#endif
    if ((Flg & BRANCH_AT_TEXT_END) != 0)
    {
        for (i = 0; i < Num; i++)
        {
            drawMessageText(Pos_x + Skip * i, Pos_y, BranchMessage(BRANCH_STR(Str_idx, i, Mode)), Mode * MOJI_PROPORTIONAL | MOJI_PRI_MESSAGE);
        }
    }
    else
    {
        for (i = 0; i < Num; i++)
        {
            drawMessageText(M_ofs + Skip * i, pMoji->Pos_y_def + 16, BranchMessage(BRANCH_STR(Str_idx, i, Mode)), Mode * MOJI_PROPORTIONAL | MOJI_PRI_MESSAGE);
        }
    }
    pMoji->Mess_flg = (pMoji->Mess_flg & (0xFF & ~MESS_CHOICE)) | (UCHAR)Sel_no;
    return;
}
