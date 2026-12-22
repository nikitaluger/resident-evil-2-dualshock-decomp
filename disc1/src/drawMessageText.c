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
extern MOJIDISP gMojiDispPtr;
#define Moji gMojiDispPtr
extern ULONG gKeyTrigger;
extern ULONG gKeyHeld;
extern ULONG gStopFlags;
extern UCHAR gMainVloop;
extern UCHAR gBranchMessageText[220];
extern USHORT gBranchMessageOffsetTable[42];
extern UCHAR D_80010A40[4];
#define MojiSelStr D_80010A40
#define Main_Vloop gMainVloop
#define KeyPress(mask) (gKeyTrigger & (mask))
#define G_Key gKeyHeld
#define G_Stop_flg gStopFlags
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
#define SoundEffect(bank, no, mode, pVec) stageSoundEffect(SE_STAD(bank, no, mode), pVec)
#define BranchMessage(Msg) (&gBranchMessageText[gBranchMessageOffsetTable[Msg]])
#define BRANCH_STR(idx, i, mode) ((idx) + (i) * 2 + (mode))
#define pMessageFlag(mask) (pMoji->Mess_flg & (mask))
LONG printText();
void MessPrint();
INT stageSoundEffect(ULONG bits, void* pVec);

typedef struct
{
    UCHAR pad0[0x23F8];
    UCHAR Cbuf_id;
} GLOBAL_M;
extern GLOBAL_M gGame;
#define G gGame
#define MOJI_PRI_FIELD 0x0F
#define MSG_OP_PAGE 0xFD
#define MSG_OP_SPEED 0xFA
#define MSG_OP_NEWLINE 0xFC
#define MSG_OP_COLOR 0xF9
#define MSG_OP_ITEM 0xF8
#define MSG_OP_FIRST 0xEE
extern SCHAR gMessKerningTbl[174];
#define Prop_tbl gMessKerningTbl
#define MOJI_CLUT 0x7810
#define MOJI_PRI_MASK 0x07
#define MSG_OP_END 0xFE
#define MSG_OP_GLYPH_EE 0xEE
#define MSG_OP_GLYPH_EF 0xEF
#define MSG_OP_GLYPH_F0 0xF0
#define MSG_OP_NAME_END 0xF7
#define MSG_OP_NO_GLYPH 0xF5
#define PROP_GLYPH_NUM 87
#define MOJI_CODE_SPRT 0x64808080
#define MOJI_CELL_WH 0x000E000E
#define GLYPH_U(c) (((c) % 18) * MOJI_CELL_W)
#define GLYPH_V(c) (((c) / 18) * 14)
#define PROP_GLYPH(x, adv, idx) ((x) -= (SCHAR)Prop_tbl[idx], (adv) = (SCHAR)Prop_tbl[(idx) + 1] + (SCHAR)Prop_tbl[idx])
UCHAR* getNameTextPtr(UCHAR Item_id);
void addPrimToList();
/**
 * Draws the current message text into the Moji sprite buffer: walks the text from Mess_top to
 * Mess_end, handles the control codes (page/speed/end, colour, newline, item names, the 0xEE-0xF0
 * glyph variants), builds one SPRT per glyph with optional proportional spacing, and links each sprite
 * into the ordering table for the message priority. Leaves the sprite cursor and the saved text
 * position updated for the next frame.
 */
VOID drawMessageText(MOJIDISP* pMoji)
{
    register UCHAR* pMp;        // read cursor into the text
    register UCHAR* pMp_keep;   // position saved at an 0xF8 name, restored by 0xF7
    register ULONG D0;          // scratch: item id, then glyph code (doubled to index Prop_tbl)
    register ULONG D1;          // glyph code before the current one
    register ULONG Size;        // advance of the current glyph
    register ULONG Attr;        // Mess_attr & MOJI_PROPORTIONAL
    register ULONG Clt;         // CLUT word of the sprites (colour set by 0xF9 codes)
    register ULONG Prio;        // draw mode slot of the priority
    register ULONG Pos_xy;      // x | (y << 16) of the next glyph
    register ULONG* pOt;        // draw mode primitive the sprites are linked after
    register SPRT* pP;          // next free sprite
    register SPRT* pP_limit;    // end of the sprite buffer
    register DR_MODE* pDr_mode; // draw mode pair of the priority

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G.Cbuf_id] + 256;
    Clt = MOJI_CLUT;
    pMoji->Mess_pos_y = pMoji->Pos_y_def;
    Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
    if (pMoji->Mess_attr & MOJI_PRI_FIELD)
    {
        Prio = (pMoji->Mess_attr & MOJI_PRI_MASK) << 1;
    }
    else
    {
        Prio = 6;
    }
    pDr_mode = &pMoji->Moji_mode[G.Cbuf_id][Prio];
    Attr = pMoji->Mess_attr & MOJI_PROPORTIONAL;
    pMp = pMoji->Mess_top;
    while (pMp != pMoji->Mess_end)
    {
        Size = MOJI_CELL_W;
        if (*pMp)
        {
            switch (*pMp)
            {
            case MSG_OP_PAGE:
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
            case MSG_OP_SPEED:
                pMp++;
            case MSG_OP_END:
                pMp++;
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
                continue;
            case MSG_OP_COLOR:
                pMp++;
                Clt = (*pMp << 7) | MOJI_CLUT;
                pMp++;
                continue;
            case MSG_OP_NEWLINE:
                pMp++;
                pMoji->Mess_pos_y += 16;
                Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
                continue;
            case MSG_OP_GLYPH_EE:
                pMp++;
                do
                {
                    pP->v0 = GLYPH_V(*pMp) - 0x2E;
                } while (0);
                pOt = (ULONG*)pDr_mode;
                goto moji_touroku;
            case MSG_OP_GLYPH_EF:
                pMp++;
                pOt = (ULONG*)(pDr_mode + 1);
                pP->v0 = GLYPH_V(*pMp);
                goto moji_touroku;
            case MSG_OP_GLYPH_F0:
                pMp++;
                pOt = (ULONG*)(pDr_mode + 1);
                pP->v0 = GLYPH_V(*pMp) - 0x3C;
                goto moji_touroku;
            case MSG_OP_ITEM:
                pMp_keep = pMp;
                if (pMp[1])
                {
                    D0 = pMp[1];
                }
                else
                {
                    D0 = pMoji->Mess_item;
                }
                pMp = getNameTextPtr(D0);
                continue;
            case MSG_OP_NAME_END:
                pMp = pMp_keep + 2;
                continue;
            case MSG_OP_NO_GLYPH:
                break;
            default:
                do
                {
                    pP->v0 = GLYPH_V(*pMp) + 0x1C;
                } while (0);
                pOt = (ULONG*)pDr_mode;
// glyph tail shared by default and the 0xEE/0xEF/0xF0 cases: proportional trim, then the sprite
moji_touroku:
                if (Attr)
                {
                    D0 = *pMp;
                    if (D0 < PROP_GLYPH_NUM)
                    {
                        D1 = pMp[-1];
                        if (D1 != MSG_OP_GLYPH_EE && D1 != MSG_OP_GLYPH_EF && D1 != MSG_OP_GLYPH_F0)
                        {
                            D0 <<= 1;
                            PROP_GLYPH(Pos_xy, Size, D0);
                        }
                    }
                }
                *(ULONG*)&pP->x0 = Pos_xy;
                *(ULONG*)&pP->r0 = MOJI_CODE_SPRT;
                pP->u0 = GLYPH_U(*pMp);
                pP->clut = Clt;
                *(ULONG*)&pP->w = MOJI_CELL_WH;
                addPrimToList(pOt, pP);
                pP++;
                if (pP == pP_limit)
                {
                    goto message_exit;
                }
            }
        }
        else if (Attr)
        {
            PROP_GLYPH(Pos_xy, Size, 0);
        }
        pMp++;
        Size = -(-(Size + 256UL) + 256UL); // leaves Size unchanged; form kept for code generation
        Pos_xy += Size;
    }
message_exit:
    Moji.pSprt_keep = pP;
    pMoji->Mess_pos_x = Pos_xy;
}
