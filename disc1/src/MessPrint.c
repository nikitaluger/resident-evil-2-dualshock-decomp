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
extern MOJIDISP gMojiDispPtr;
#define Moji gMojiDispPtr
extern SCHAR gMessKerningTbl[174];
#define Prop_tbl gMessKerningTbl
extern UCHAR gCbufId;
#define G_Cbuf_id gCbufId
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
 * Prints a message string as MOJI glyph sprites at the given position, handling priority/color
 * attributes, proportional spacing, and glyph-page control codes.
 */
VOID MessPrint(ULONG x, ULONG y, UCHAR* msg, ULONG attr)
{
    register ULONG* ot;       // draw mode primitive the sprite is linked after
    register ULONG* otBase;   // draw mode of the base glyph page
    register ULONG* otAlt;    // draw mode of the second glyph page (3 words on)
    register ULONG glyph;     // glyph code doubled to index Prop_tbl
    register ULONG advance;   // advance of the current glyph
    register ULONG clut;      // CLUT word of the sprites
    register ULONG prioSlot;  // draw mode slot (priority * 2)
    register SPRT* sprt;      // next free sprite
    register SPRT* sprtEnd;   // end of the sprite buffer

    sprt = Moji.pSprt_keep;
    sprtEnd = Moji.Prim_sprt[G_Cbuf_id] + 256;

    prioSlot = (attr & MOJI_PRI_MASK) << 1;

    otBase = (ULONG*)&Moji.Moji_mode[G_Cbuf_id][prioSlot];
    otAlt = otBase + 3;

    clut = ((attr & MOJI_COL_MASK) << 3) | MOJI_CLUT;

#ifdef LOCALE_TEX_PAL
    attr = 0;
#else
    attr &= MOJI_PROPORTIONAL;
#endif

    while (*msg != MSG_OP_END)
    {
        advance = MOJI_CELL_W;
        if (*msg)
        {
            switch (*msg)
            {
            case MSG_OP_NAME_END:
            case MSG_OP_END:
                return;

            case MSG_OP_NO_GLYPH:
                goto moji_next;
            case MSG_OP_HALF_SPACE:
                x += MOJI_CELL_W / 2;
                goto moji_next;

            case MSG_OP_GLYPH_EE:
                msg++;
                ot = otBase;
                sprt->v0 = GLYPH_V(*msg) - 0x2E;
                break;

            case MSG_OP_GLYPH_EF:
                msg++;
                ot = otAlt;
                sprt->v0 = GLYPH_V(*msg);
                break;

            case MSG_OP_GLYPH_F0:
                msg++;
                ot = otAlt;
                sprt->v0 = GLYPH_V(*msg) - 0x3C;
                break;

            default:
                ot = otBase;
                sprt->v0 = GLYPH_V(*msg) + 0x1C;
                if (attr)
                {
                    glyph = *msg;
                    if (glyph < PROP_GLYPH_NUM)
                    {
                        glyph <<= 1;
                        PROP_GLYPH(x, advance, glyph);
                    }
                }
            }

            *(ULONG*)&sprt->r0 = MOJI_CODE_SPRT;
            *(ULONG*)&sprt->w = MOJI_CELL_WH;
            *(ULONG*)&sprt->x0 = x | (y << 16);
            sprt->u0 = GLYPH_U(*msg);
            sprt->clut = clut;

            addPrim(ot, sprt);
            sprt++;
            if (sprt == sprtEnd)
            {
                goto name_disp_exit;
            }
        }
        else
        {
            if (attr)
            {
                PROP_GLYPH(x, advance, 0);
            }
        }
        x += advance;

moji_next:
        msg++;
    }

name_disp_exit:
    Moji.pSprt_keep = sprt;
}
