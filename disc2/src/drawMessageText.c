/* identical to func_800313A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
} MOJIDISP;
extern MOJIDISP gCharDisp;
#define Moji gCharDisp
extern SCHAR gMojiPropBearing[174];
#define Prop_tbl gMojiPropBearing
extern UCHAR gDrawBufferId;
#define G_Cbuf_id gDrawBufferId
#define MOJI_PRI_MASK 0x07
#define MOJI_COL(c) ((c) << 4)
#define MOJI_PROPORTIONAL (1 << 14)
#define MOJI_CELL_W 14
#define MOJI_CELL_WH 0x000E000E
#define MOJI_CLUT 0x7810
#define MOJI_CODE_SPRT 0x64808080
#define GLYPH_U(c) (((c) % 18) * MOJI_CELL_W)
#define GLYPH_V(c) (((c) / 18) * 14)
#define PROP_GLYPH(x, adv, idx) ((x) -= (SCHAR)Prop_tbl[idx], (adv) = (SCHAR)Prop_tbl[(idx) + 1] + (SCHAR)Prop_tbl[idx])
#define PROP_GLYPH_NUM 87
#define MSG_OP_NAME_END 0xF7
#define MSG_OP_GLYPH_EE 0xEE
#define MSG_OP_GLYPH_EF 0xEF
#define MSG_OP_GLYPH_F0 0xF0
#define MOJI_COL_MASK 0xF0
#define MSG_OP_END 0xFE
#define MSG_OP_NO_GLYPH 0xF5
#define MSG_OP_HALF_SPACE 0xF6
typedef struct { ULONG addr : 24; ULONG len : 8; } P_TAG;
#define getaddr(p) (((P_TAG*)(p))->addr)
#define setaddr(p, a) (((P_TAG*)(p))->addr = (a))
#define addPrim(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (ULONG)(p)); }
/**
 * Draws a message string as textured glyph sprites at (Pos_x, Pos_y): walks the message bytes, maps
 * each glyph code to its page/CLUT tile, optionally applies proportional spacing from Prop_tbl, links
 * every sprite into the priority ordering list and stores the next free sprite. Returns early at the
 * end-of-name/end-of-message codes or when the sprite buffer is full.
 */
VOID drawMessageText(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr)
{
    register ULONG* pOt;       // draw mode primitive the sprite is linked after
    register ULONG* pOt_keep0; // draw mode of the base glyph page
    register ULONG* pOt_keep1; // draw mode of the second glyph page (3 words on)
    register ULONG D0;         // glyph code doubled to index Prop_tbl
    register ULONG Size;       // advance of the current glyph
    register ULONG Clt;        // CLUT word of the sprites
    register ULONG column;     // draw mode slot (priority * 2)
    register SPRT* pP;         // next free sprite
    register SPRT* pP_limit;   // end of the sprite buffer

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G_Cbuf_id] + 256;

    column = (Attr & MOJI_PRI_MASK) << 1;

    pOt_keep0 = (ULONG*)&Moji.Moji_mode[G_Cbuf_id][column];
    pOt_keep1 = pOt_keep0 + 3;

    Clt = ((Attr & MOJI_COL_MASK) << 3) | MOJI_CLUT;

#ifdef LOCALE_TEX_PAL
    Attr = 0;
#else
    Attr &= MOJI_PROPORTIONAL;
#endif

    while (*pMess != MSG_OP_END)
    {
        Size = MOJI_CELL_W;
        if (*pMess)
        {
            switch (*pMess)
            {
            case MSG_OP_NAME_END:
            case MSG_OP_END:
                return;

            case MSG_OP_NO_GLYPH:
                goto moji_next;
            case MSG_OP_HALF_SPACE:
                Pos_x += MOJI_CELL_W / 2;
                goto moji_next;

            case MSG_OP_GLYPH_EE:
                pMess++;
                pOt = pOt_keep0;
                pP->v0 = GLYPH_V(*pMess) - 0x2E;
                break;

            case MSG_OP_GLYPH_EF:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = GLYPH_V(*pMess);
                break;

            case MSG_OP_GLYPH_F0:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = GLYPH_V(*pMess) - 0x3C;
                break;

            default:
                pOt = pOt_keep0;
                pP->v0 = GLYPH_V(*pMess) + 0x1C;
                if (Attr)
                {
                    D0 = *pMess;
                    if (D0 < PROP_GLYPH_NUM)
                    {
                        D0 <<= 1;
                        PROP_GLYPH(Pos_x, Size, D0);
                    }
                }
            }

            *(ULONG*)&pP->r0 = MOJI_CODE_SPRT;
            *(ULONG*)&pP->w = MOJI_CELL_WH;
            *(ULONG*)&pP->x0 = Pos_x | (Pos_y << 16);
            pP->u0 = GLYPH_U(*pMess);
            pP->clut = Clt;

            addPrim(pOt, pP);
            pP++;
            if (pP == pP_limit)
            {
                goto name_disp_exit;
            }
        }
        else
        {
            if (Attr)
            {
                PROP_GLYPH(Pos_x, Size, 0);
            }
        }
        Pos_x += Size;

moji_next:
        pMess++;
    }

name_disp_exit:
    Moji.pSprt_keep = pP;
}
