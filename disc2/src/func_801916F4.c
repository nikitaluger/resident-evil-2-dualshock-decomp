/* identical to func_801916F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long ULONG;
typedef int LONG;

typedef struct {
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
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    UCHAR r1, g1, b1, code1;
    SHORT x1, y1;
    UCHAR u1, v1;
    USHORT tpage;
    UCHAR r2, g2, b2, code2;
    SHORT x2, y2;
    UCHAR u2, v2;
    USHORT pad2;
    UCHAR r3, g3, b3, code3;
    SHORT x3, y3;
    UCHAR u3, v3;
    USHORT pad3;
} POLY_GT4;

typedef struct {
    SHORT vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    USHORT Rno;
    USHORT Ctr;
    UCHAR Addpos;
    UCHAR Addctr;
    USHORT Ctr2;
    POLY_GT4 Pgt4[2][256];
    SVECTOR Pos[17][17];
    SHORT Dist[17][17];
    USHORT Pad7352;
    POLY_FT4 Blood[3][2][16][8];
    USHORT Move_start;
    USHORT Free;
} DIESPR;

extern DIESPR *D_801938C4;
#define pDiespr D_801938C4

extern ULONG D_800CFB2C;
#define SysFlag(mask) (D_800CFB2C & (mask))
#define SYS_DIE_BLOOD (1UL << 8)

s32 func_8008CD48(s32);
SHORT func_8008D2AC(s32);
void func_8008FA60(POLY_GT4 *);

#define rcos(x) func_8008CD48((x))
#define SquareRoot0(x) func_8008D2AC((x))
#define SetPolyGT4(p) func_8008FA60((p))

VOID func_801916F4(VOID)
{
    SHORT Ctr1;
    SHORT Ctr2;
    SHORT Ctr3;
    SHORT Wx;
    SHORT Wy;
    UCHAR Tx;
    UCHAR Ty;
    POLY_GT4* pPgt4;
    SHORT Dx;
    SHORT Dz;
    SHORT Dist;

    for (Ctr3 = 0; Ctr3 < 2; Ctr3++)
    {
        pPgt4 = &pDiespr->Pgt4[Ctr3][0];
        Wy = 0;
        for (Ctr2 = 0; Ctr2 < 17; Ctr2++)
        {
            Wx = 0;
            for (Ctr1 = 0; Ctr1 < 17; Ctr1++)
            {
                if (Ctr3 != 0)
                {
                    pDiespr->Pos[Ctr1][Ctr2].vx = Ctr1 * 30;
                    pDiespr->Pos[Ctr1][Ctr2].vz = Ctr2 * 11;
                    Dz = (pDiespr->Pos[Ctr1][Ctr2].vz += rcos(Ctr1 << 12) >> 9);
                    pDiespr->Pos[Ctr1][Ctr2].vy = 530;
                    Dx = 240 - Ctr1 * 30;
                    Dz = 88 - Dz;
                    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
                    pDiespr->Dist[Ctr1][Ctr2] = Dist;
                }
                if ((Ctr2 != 0x10) && (Ctr1 != 0x10))
                {
                    SetPolyGT4(pPgt4);
                    pPgt4->tpage = 0xB5;
                    pPgt4->clut = 0x7FC0;
                    *(ULONG*)&pPgt4->r0 = 0x3E202020;
                    *(ULONG*)&pPgt4->r1 = 0x3E202020;
                    *(ULONG*)&pPgt4->r2 = 0x3E202020;
                    *(ULONG*)&pPgt4->r3 = 0x3E202020;
                    Tx = (Ctr1 == 0xF) ? 0x0F : 0x10;
                    Ty = (Ctr2 == 0xF) ? 0x03 : 0x04;
                    pPgt4->u0 = Wx;
                    pPgt4->v0 = Wy;
                    pPgt4->u1 = Tx + Wx;
                    pPgt4->v1 = Wy;
                    pPgt4->u2 = Wx;
                    pPgt4->v2 = Wy + Ty;
                    pPgt4->u3 = Tx + Wx;
                    pPgt4->v3 = Wy + Ty;
                    pPgt4++;
                    Wx += 16;
                }
            }
            Wy += 4;
        }
    }

    pDiespr->Ctr = 0;
    pDiespr->Free = 0;
    pDiespr->Addpos = 0x0F;
    pDiespr->Addctr = 1;
    pDiespr->Move_start = SysFlag(SYS_DIE_BLOOD) ? 0x34 : 0x16;
}
