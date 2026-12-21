/* identical to func_80031070 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
UCHAR* getItemNameText(UCHAR Item_id);
void addPrimitive();
/**
 * "Draws an item's name as glyph sprites at the given screen position, handling proportional spacing
 * and glyph-page selection."
 */
VOID drawItemNameSprite(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id)
{
    register UCHAR* pName;       // read cursor into the name
    register DR_MODE* pOt;       // draw mode primitive the sprite is linked after
    register DR_MODE* pOt_keep0; // draw mode of the base glyph page
    register DR_MODE* pOt_keep1; // draw mode of the second glyph page
    register ULONG Clt;          // CLUT word of the sprites
    register ULONG Prio;         // draw mode slot of the priority
    register ULONG D0;           // glyph code doubled to index Prop_tbl
    register ULONG Adv;          // advance of the current glyph
    register SPRT* pP;           // next free sprite
    register SPRT* pP_limit;     // end of the sprite buffer
    ULONG y_high;                // Pos_y << 16, the y half of the packed x0|y0

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt[G_Cbuf_id] + 256;

    Prio = (Attr & MOJI_PRI_MASK) << 1;
    if (!Prio)
    {
        Prio = 6;
    }

    pOt_keep0 = Moji.Moji_mode[G_Cbuf_id] + Prio;

    Clt = ((Attr & MOJI_COL(3)) << 3) | MOJI_CLUT;

    pName = getItemNameText((UCHAR)Item_id);

#ifdef LOCALE_TEX_PAL
    Attr = 0;
#else
    Attr &= MOJI_PROPORTIONAL;
#endif
    pOt_keep1 = pOt_keep0 + 1;
    while (*pName != MSG_OP_NAME_END)
    {
        Adv = MOJI_CELL_W;
        switch (*pName)
        {
        case 0:
            if (Attr)
            {
                PROP_GLYPH(Pos_x, Adv, 0);
            }
            goto p_inc;
        case MSG_OP_GLYPH_EE:
            pName++;
            pOt = pOt_keep0;
            pP->v0 = GLYPH_V(*pName) - 0x2E;
            break;
        case MSG_OP_GLYPH_EF:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = GLYPH_V(*pName);
            break;
        case MSG_OP_GLYPH_F0:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = GLYPH_V(*pName) - 0x3C;
            break;
        default:
            pOt = pOt_keep0;
            pP->v0 = GLYPH_V(*pName) + 0x1C;
            if (Attr)
            {
                D0 = *pName;
                if (D0 < PROP_GLYPH_NUM)
                {
                    D0 <<= 1;
                    PROP_GLYPH(Pos_x, Adv, D0);
                }
            }
            break;
        }
        y_high = Pos_y << 16;
        do
        {
        } while (0);
        // sprite stored as words: rgb+code, x0|y0, w|h
        *(ULONG*)&pP->r0 = MOJI_CODE_SPRT;
        *(ULONG*)&pP->x0 = (Pos_x & 0xFFFF) | y_high;
        *(ULONG*)&pP->w = MOJI_CELL_WH;
        pP->u0 = GLYPH_U(*pName);
        pP->clut = Clt;
        addPrimitive(pOt, pP);
        pP++;
        if (pP == pP_limit)
        {
            goto name_disp_exit;
        }
p_inc:
        pName++;
        Pos_x += Adv;
    }
name_disp_exit:
    Moji.pSprt_keep = pP;
}
