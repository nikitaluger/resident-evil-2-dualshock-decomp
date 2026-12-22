/* identical to func_8002FA54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern MOJIDISP gCharDisp;
#define Moji gCharDisp
extern ULONG D_800CE310;
extern ULONG D_800CE30C;
extern ULONG D_800CFBDC;
extern UCHAR D_800DFC1A;
extern UCHAR D_800A1F64[220];
extern USHORT D_800A2040[42];
extern UCHAR D_80010A40[4];
#define MojiSelStr D_80010A40
#define Main_Vloop D_800DFC1A
#define KeyPress(mask) (D_800CE310 & (mask))
#define G_Key D_800CE30C
#define G_Stop_flg D_800CFBDC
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
#define SoundEffect(bank, no, mode, pVec) func_8005BA28(SE_STAD(bank, no, mode), pVec)
#define BranchMessage(Msg) (&D_800A1F64[D_800A2040[Msg]])
#define BRANCH_STR(idx, i, mode) ((idx) + (i) * 2 + (mode))
#define pMessageFlag(mask) (pMoji->Mess_flg & (mask))
LONG func_8002FA28();
void func_800313A4();
INT func_8005BA28(ULONG bits, void* pVec);
extern UCHAR gAsciiHexDigitTbl[2][17];
#define ascii_tbl gAsciiHexDigitTbl
/**
 * Formats a printf-style string with %s, %c and %d conversions into the message-drawing packet buffer
 * at (x, y) with the given attribute, advancing the buffer pointer. Returns the packet length.
 */
LONG formatMojiText(ULONG x, ULONG y, ULONG attr, UCHAR** pSave)
{
    register UCHAR* pOut;   // write cursor into the packet
    register UCHAR* pDigit; // digit characters (ascii_tbl[0])
    register UCHAR* pFmt;   // read cursor into the format string
    register LONG i;        // scratch: '%' address, digit divisor, loop count, then packet length
    register LONG Pad;      // %d: pad characters still to emit
    register LONG Arg;      // current variadic argument
    register LONG j;        // variadic arguments consumed
    register LONG Keta;     // %d: number of decimal digits
    register LONG Width;    // %d: field width (0 = none), counted down as characters are emitted
    register LONG Sign;     // %d: +1 for non-negative, -1 for negative
    register UCHAR** pAp;   // variadic argument cursor (stack slots after pSave)
    LONG packet_start;      // start of the packet (Moji.pBuff_ptr)
    LONG packet_len;        // pOut minus packet_start

    pFmt = *pSave;
    pAp = pSave + 1;
    j = 0;

    if (*pFmt)
    {
        pOut = Moji.pBuff_ptr;
        if (pOut < Moji.Moji_buff + 0x2C0)
        {
            *(USHORT*)pOut = (USHORT)x;
            *(USHORT*)(pOut + 2) = (USHORT)y;
            *(USHORT*)(pOut + 4) = (USHORT)attr;
            pOut += 6;

            do
            {
                pDigit = ascii_tbl[0];
                if (*pFmt == 0x25)
                {
                    i = (LONG)pFmt;
                    j++;
                    pAp++;
                    Arg = (LONG)pAp[-1];

                    pFmt = (UCHAR*)i + 1;

                    Width = 0;
                    if (((UCHAR*)i)[1] >= '0' && ((UCHAR*)i)[1] <= '9')
                    {
                        do
                        {
                            Width *= 10;
                            Width += *pFmt - '0';
                            pFmt++;
                        } while (*pFmt >= '0' && *pFmt <= '9');
                    }

                    switch (*pFmt++)
                    {
                    case 0x25:
                        *pOut++ = 0x25;
                        break;
                    case 0x73:
                        while (*(UCHAR*)Arg)
                        {
                            *pOut++ = *(UCHAR*)Arg;
                            Arg++;
                        }
                        break;
                    case 99:
                        *pOut++ = (UCHAR)Arg;
                        break;
                    case 100:
                        Sign = 1;
                        if (Arg < 0)
                        {
                            Sign = -1;
                            *pOut++ = 0x2D;
                        }
                        Keta = 1;
                        i = 1;
                        x = Arg * Sign;
                        while ((LONG)x / i >= 10)
                        {
                            i *= 10;
                            Keta++;
                        }
                        if (Width)
                        {
                            Pad = Width - Keta;
                            if (Sign == -1)
                            {
                                Pad--;
                                Width--;
                                while (Pad > 0)
                                {
                                    *pOut = 0x2D;
                                    *(pOut - 1) = 0x20;
                                    pOut++;
                                    Pad--;
                                    Width--;
                                }
                            }
                            else
                            {
                                while (Pad > 0)
                                {
                                    *pOut++ = 0x20;
                                    Pad--;
                                    Width--;
                                }
                            }
                            while (Width)
                            {
                                *pOut++ = pDigit[Arg / i % 10 * Sign];
                                Arg %= i;
                                i /= 10;
                                Width--;
                            }
                            break;
                        }
                        do
                        {
                            *pOut++ = pDigit[Arg / i % 10 * Sign];
                            Arg %= i;
                            i /= 10;
                        } while (--Keta);
                        break;
                    default:
                        pAp = pSave + 1;
                        j--;
                        for (i = 0; i < j; i++)
                        {
                            pAp++;
                        }
                        pFmt = (UCHAR*)i; // i is the loop count here, not an address
                        goto skip;
                    }
                }
                else
                {
skip:
                    *pOut++ = *pFmt++;
                }
            } while (*pFmt);

            *pOut++ = 0;

            packet_start = (LONG)Moji.pBuff_ptr;
            i = pOut - (UCHAR*)packet_start;
            packet_len = -(-((ULONG)i + (ULONG)packet_start) + (ULONG)packet_start); // equals i; form kept for code generation
            Moji.pBuff_ptr = (UCHAR*)(((ULONG)pOut + 1) >> 1 << 1);

            return packet_len - 7;
        }
    }
}
