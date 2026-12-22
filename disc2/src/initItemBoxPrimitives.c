/* identical to func_80070E58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
#define VOID void

typedef struct { UCHAR tag[4]; UCHAR r0, g0, b0, code; SHORT x0, y0; UCHAR u0, v0; USHORT clut; USHORT w, h; } SPRT;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    SHORT x1, y1;
    UCHAR u1, v1;
    USHORT tpage;
    SHORT x2, y2;
    UCHAR u2, v2;
    USHORT pad2;
    SHORT x3, y3;
    UCHAR u3, v3;
    USHORT pad3;
} POLY_FT4;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    SHORT x1, y1;
    SHORT x2, y2;
    SHORT x3, y3;
} POLY_F4;
typedef struct
{
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    SHORT x1, y1;
} LINE_F2;

#define setSprt(p) do { ((SPRT*)(p))->tag[3] = 4; ((SPRT*)(p))->code = 0x64; } while (0)

extern UCHAR gItemBoxCharTable[25][4];
#define Ibox_char_tbl gItemBoxCharTable
extern SHORT D_800D5BF8;
extern SHORT D_800D5BFA;

USHORT computeClut(ULONG, ULONG);
ULONG getTPage(ULONG, ULONG, ULONG, ULONG);
VOID setPolyF4(POLY_F4*);
VOID setPolyFt4(POLY_FT4*);

#define ST_PRIM_A ((POLY_FT4*)0x80198000)
#define ST_PRIM_B ((POLY_F4*)0x80198800)
#define ST_PRIM_C ((LINE_F2*)0x80199000)
#define ST_PRIM_D ((SPRT*)0x80199200)

/**
 * Builds the GPU primitive packets for the item box screen: 25 character sprites from the item-box
 * character table, six textured quads, four flat quads and six lines, all written into fixed scratch
 * buffers. It finishes by storing the item-box layout values 7 and 14.
 */
VOID initItemBoxPrimitives(VOID)
{
    register POLY_FT4* pft4;
    register POLY_F4* pf4;
    LINE_F2* lf2;
    register SPRT* sp;
    register ULONG clut;
    register ULONG i;
    register ULONG j;

    pft4 = ST_PRIM_A;
    pf4 = ST_PRIM_B;
    lf2 = ST_PRIM_C;
    sp = ST_PRIM_D;
    clut = computeClut(0, 487);

    for (i = 25; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            setSprt(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = Ibox_char_tbl[i][0];
            sp->v0 = Ibox_char_tbl[i][1];
            sp->w = (USHORT)Ibox_char_tbl[i][2];
            sp->h = (USHORT)Ibox_char_tbl[i][3];
            sp->clut = clut;
            sp++;
        }
    }

    for (i = 6; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            setPolyFt4(pft4);
            pft4->u0 = 0x28;
            pft4->v0 = 0x5A + 0x1E * i;
            pft4->u1 = 0x50;
            pft4->v1 = 0x5A + 0x1E * i;
            pft4->u2 = 0x28;
            pft4->v2 = 0x78 + 0x1E * i;
            pft4->u3 = 0x50;
            pft4->v3 = 0x78 + 0x1E * i;
            pft4->tpage = getTPage(1, 0, 448, 256);
            pft4->clut = computeClut(0, 485);
            pft4->code &= 0xFD;
            pft4->r0 = 0x80;
            pft4->g0 = 0x80;
            pft4->b0 = 0x80;
            pft4++;
        }
    }

    for (i = 4; i > 0; )
    {
        i--;
        for (j = 2; j != 0; j--)
        {
            setPolyF4(pf4);
            pf4->code |= 0x02;
            pf4->r0 = 0x20;
            pf4->g0 = 0x20;
            pf4->b0 = 0x40;
            pf4++;
        }
    }

    for (i = 6; i > 0; )
    {
        i--;
        lf2->tag[3] = 3;
        lf2->code = 0x40;
        lf2->r0 = 0x80;
        lf2->g0 = 0x20;
        lf2->b0 = 0x20;
        lf2->code &= 0xFD;
        lf2++;
    }

    D_800D5BF8 = 7;
    D_800D5BFA = 14;
}
