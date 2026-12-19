typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long ULONG;
typedef long LONG;
#define VOID void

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

typedef struct {
    UCHAR pad[0x7354];
    POLY_FT4 Blood[3][2][16][8];
} DIESPR;

typedef struct {
    UCHAR pad[0x208];
    DIESPR *base;
} Glob_801919F4;

extern Glob_801919F4 dieDemo;
#define pDiespr dieDemo.base

VOID setPolyFT4(POLY_FT4*);
#define SetPolyFT4(p) setPolyFT4(p)
#define FT4_CODE 0x2C000000

/**
 * Builds the die-demo blood-sprite primitives: for every layer, frame, row and column it initialises a
 * POLY_FT4 with the blood tpage/CLUT and colour code and sets its tiled UV rectangle. The last column
 * and row use a shorter tile so the sheet edge lines up.
 */
VOID setupBloodSprites(VOID)
{
    SHORT col;
    SHORT row;
    SHORT frame;
    SHORT layer;
    UCHAR uWidth;
    UCHAR vHeight;
    SHORT u;
    SHORT v;
    POLY_FT4* pBlood;

    for (layer = 0; layer < 3; layer++)
    {
        for (frame = 0; frame < 2; frame++)
        {
            v = 64;
            pBlood = &pDiespr->Blood[layer][frame][0][0];
            for (row = 0; row < 16; row++)
            {
                u = 0;
                for (col = 0; col < 8; col++)
                {
                    SetPolyFT4(pBlood);
                    pBlood->tpage = 0x95;
                    pBlood->clut = 0x7FC0;
                    *(ULONG*)&pBlood->r0 = FT4_CODE;
                    uWidth = (col == 7) ? 0x1F : 0x20;
                    vHeight = (row == 15) ? 7 : 8;
                    pBlood->u0 = u;
                    pBlood->v0 = v;
                    pBlood->u1 = uWidth + u;
                    pBlood->v1 = v;
                    pBlood->u2 = u;
                    pBlood->v2 = v + vHeight;
                    pBlood->u3 = uWidth + u;
                    pBlood->v3 = v + vHeight;
                    pBlood++;
                    u += 32;
                }
                v += 8;
            }
        }
    }
}
