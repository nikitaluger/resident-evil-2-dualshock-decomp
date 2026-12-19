/* identical to func_801919F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern Glob_801919F4 D_801936BC;
#define pDiespr D_801936BC.base

VOID func_8008FA38(POLY_FT4*);
#define SetPolyFT4(p) func_8008FA38(p)
#define FT4_CODE 0x2C000000

VOID func_801919F4(VOID)
{
    SHORT Ctr1;
    SHORT Ctr2;
    SHORT Ctr3;
    SHORT Ctr4;
    UCHAR Tx;
    UCHAR Ty;
    SHORT Wx;
    SHORT Wy;
    POLY_FT4* pBlood;

    for (Ctr4 = 0; Ctr4 < 3; Ctr4++)
    {
        for (Ctr3 = 0; Ctr3 < 2; Ctr3++)
        {
            Wy = 64;
            pBlood = &pDiespr->Blood[Ctr4][Ctr3][0][0];
            for (Ctr2 = 0; Ctr2 < 16; Ctr2++)
            {
                Wx = 0;
                for (Ctr1 = 0; Ctr1 < 8; Ctr1++)
                {
                    SetPolyFT4(pBlood);
                    pBlood->tpage = 0x95;
                    pBlood->clut = 0x7FC0;
                    *(ULONG*)&pBlood->r0 = FT4_CODE;
                    Tx = (Ctr1 == 7) ? 0x1F : 0x20;
                    Ty = (Ctr2 == 15) ? 7 : 8;
                    pBlood->u0 = Wx;
                    pBlood->v0 = Wy;
                    pBlood->u1 = Tx + Wx;
                    pBlood->v1 = Wy;
                    pBlood->u2 = Wx;
                    pBlood->v2 = Wy + Ty;
                    pBlood->u3 = Tx + Wx;
                    pBlood->v3 = Wy + Ty;
                    pBlood++;
                    Wx += 32;
                }
                Wy += 8;
            }
        }
    }
}
