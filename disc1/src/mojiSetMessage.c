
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

typedef struct ROOM_WORK
{
    UCHAR pad0[0x3C];
    UCHAR* pMessage;
    UCHAR* pMessage_sub;
} ROOM_WORK;

typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* gCurrentRoom;
    UCHAR pad1[0x398C - 0x2140];
    ULONG System_flg;
    UCHAR pad2[0x39F0 - 0x3990];
    ULONG Status_flg;
    ULONG Stop_flg;
} GLOBAL;

typedef struct MOJIDISP
{
    UCHAR pad0[0x5C8C];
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

extern GLOBAL gGame;
#define G gGame
extern MOJIDISP gMojiDispPtr;
#define Moji gMojiDispPtr

extern UCHAR gMainMessageTextJP[];
extern USHORT gMainMessageOffsetJP[];
extern UCHAR gMainMessageTextAlt[];
extern USHORT gMainMessageOffsetW[];
extern UCHAR gSubMessageTextJP[];
extern USHORT gJpSubMessageOffsetTable[];
extern UCHAR gSubMessageTextAlt[];
extern USHORT gSubMessageOffsetAlt[];
#define MainMessageJP(Msg) (&gMainMessageTextJP[gMainMessageOffsetJP[(Msg)]])
#define MainMessage(Msg) (&gMainMessageTextAlt[gMainMessageOffsetW[(Msg)]])
#define SubMessageJP(Msg) (&gSubMessageTextJP[gJpSubMessageOffsetTable[(Msg)]])
#define SubMessage(Msg) (&gSubMessageTextAlt[gSubMessageOffsetAlt[(Msg)]])

#define MessageFlag(mask) (Moji.Mess_flg & (mask))
#define SysFlag(mask) (G.System_flg & (mask))
#define SY SYS_WESTERN_VER
#define SYS_WESTERN_VER (1UL << 6)
#define SYS_JAPAN_VER (1UL << 11)
#define UseAltText() (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == SYS_WESTERN_VER)
#define MESS_ON (1 << 7)
#define MESS_R0_INIT 0
#define MESS_PRESET_MASK (3 << 8)
#define MESS_PRESET_TBL (1 << 8)
#define MESS_PRESET_SUB (2 << 8)
#define MESS_PRESET_ROOM (3 << 8)
#define MESS_ATTR_ROOM_PROP (1 << 0)
#define MESS_SRC_MASK (3 << 10)
#define MESS_SRC_TBL (0 << 10)
#define MESS_SRC_SUB (1 << 10)
#define MESS_SRC_ROOM (2 << 10)
#define MESS_SRC_PTR (3 << 10)
#define MESS_ATTR_SEL_SE (1 << 13)
#define MESS_ATTR_SPEEDUP (1 << 15)
#define MOJI_PRI_MESSAGE 3
#define MOJI_PROPORTIONAL (1 << 14)
#define MOJI_ATTR_PROP MOJI_PROPORTIONAL
#define MOJI_ALT_ATTR(attr) ((attr) | MOJI_PROPORTIONAL)
#define STAT_PL_BUSY (1UL << 6)
/**
 * Opens a message in the Moji text display: given a screen position, attributes, message number and
 * stop data, it resolves the text pointer from the main/sub/room message tables or a raw pointer and
 * stores the text pointer plus display settings in gMojiDispPtr. Returns -1 when a message is already
 * showing, otherwise 0.
 */
LONG mojiSetMessage(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data)
{
    register MOJIDISP* pMoji; // alias of Moji
    register GLOBAL* pG;      // alias of G

    pMoji = &Moji;
    pG = &G;

    if (MessageFlag(MESS_ON))
    {
        return -1;
    }

    Moji.Mess_attr = MOJI_PRI_MESSAGE;
    Moji.Mess_flg = MESS_ON;
    Moji.Stop_data = Stop_data;
    Moji.Mess_r_no0 = MESS_R0_INIT;
    G.Status_flg |= STAT_PL_BUSY;
    Moji.Stop_keep = G.Stop_flg;

    // with LOCALE_TEX_PAL MOJI_PROPORTIONAL is not added; MOJI_ALT_ATTR clears it from the caller's Attr
    switch (Attr & MESS_PRESET_MASK)
    {
    case MESS_PRESET_TBL:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 185;
        Moji.Mess_attr = MESS_ATTR_SEL_SE | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
        if (UseAltText())
        {
            Moji.Mess_attr = MESS_ATTR_SEL_SE | MOJI_PRI_MESSAGE | MOJI_ATTR_PROP;
            Moji.Mess_top = MainMessage(Mess_no);
        }
        else
        {
            Moji.Mess_top = MainMessageJP(Mess_no);
        }
        break;
    case MESS_PRESET_SUB:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 186;
        Moji.Mess_attr = MESS_SRC_SUB | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
        if (UseAltText())
        {
            Moji.Mess_attr = MESS_SRC_SUB | MOJI_PRI_MESSAGE | MOJI_ATTR_PROP;
            Moji.Mess_top = SubMessage(Mess_no);
        }
        else
        {
            Moji.Mess_top = SubMessageJP(Mess_no);
        }
        break;
    case MESS_PRESET_ROOM:
        Moji.Pos_x_def = 34;
        Moji.Pos_y_def = 185;
        Moji.Mess_attr = MESS_SRC_ROOM | MOJI_PRI_MESSAGE;
        Moji.Mess_type = 0x80;
#ifndef LOCALE_TEX_PAL
        if (Attr & MESS_ATTR_ROOM_PROP)
        {
            Moji.Mess_attr = MOJI_PROPORTIONAL | MESS_SRC_ROOM | MOJI_PRI_MESSAGE;
        }
#endif
        if (UseAltText())
        {
#ifndef LOCALE_TEX_PAL
            Moji.Mess_attr |= MOJI_PROPORTIONAL;
#endif
            Moji.Mess_top = G.gCurrentRoom->pMessage_sub;
        }
        else
        {
            Moji.Mess_top = G.gCurrentRoom->pMessage;
        }
        pMoji->Mess_top += *(USHORT*)(pMoji->Mess_top + (Mess_no << 1));
        break;
    default:
        pMoji->Pos_x_def = Pos_xy;
        pMoji->Pos_y_def = Pos_xy >> 16;
        pMoji->Mess_type = (Attr & MESS_ATTR_SPEEDUP) >> 8;
        pMoji->Mess_attr = Attr;
        switch (Attr & MESS_SRC_MASK)
        {
        case MESS_SRC_TBL:
            if (UseAltText())
            {
                pMoji->Mess_attr = MOJI_ALT_ATTR(Attr);
                pMoji->Mess_top = MainMessage(Mess_no);
            }
            else
            {
                pMoji->Mess_top = MainMessageJP(Mess_no);
            }
            break;
        case MESS_SRC_SUB:
            if (UseAltText())
            {
                pMoji->Mess_attr = MOJI_ALT_ATTR(Attr);
                pMoji->Mess_top = SubMessage(Mess_no);
            }
            else
            {
                pMoji->Mess_top = SubMessageJP(Mess_no);
            }
            break;
        case MESS_SRC_ROOM:
            if (UseAltText())
            {
#ifndef LOCALE_TEX_PAL
                pMoji->Mess_attr = Attr | MOJI_PROPORTIONAL;
#endif
                pMoji->Mess_top = pG->gCurrentRoom->pMessage_sub;
            }
            else
            {
                pMoji->Mess_top = pG->gCurrentRoom->pMessage;
            }
            pMoji->Mess_top += *(USHORT*)(pMoji->Mess_top + (Mess_no << 1));
            break;
        case MESS_SRC_PTR:
            pMoji->Mess_top = (UCHAR*)Mess_no;
            break;
        }
    }
    return 0;
}
