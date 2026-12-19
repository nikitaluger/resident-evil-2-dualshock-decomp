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

extern DIESPR *gDieSpr;
#define pDiespr gDieSpr

extern ULONG gSystemFlg;
#define SysFlag(mask) (gSystemFlg & (mask))
#define SYS_DIE_BLOOD (1UL << 8)

s32 rcos(s32);
SHORT SquareRoot0(s32);
void func_8008FAA8(POLY_GT4 *);

#define rcos(x) rcos((x))
#define SquareRoot0(x) SquareRoot0((x))
#define SetPolyGT4(p) func_8008FAA8((p))

/**
 * Initializes the death-screen mesh: builds two 17x17 grids of textured GT4 polys with position
 * and distance tables, then sets the animation counters and start timing.
 */
VOID initDieScreenMesh(VOID)
{
    SHORT col;
    SHORT row;
    SHORT pass;
    SHORT texU;
    SHORT texV;
    UCHAR tileW;
    UCHAR tileH;
    POLY_GT4 *poly;
    SHORT dx;
    SHORT dz;
    SHORT dist;

    for (pass = 0; pass < 2; pass++)
    {
        poly = &pDiespr->Pgt4[pass][0];
        texV = 0;
        for (row = 0; row < 17; row++)
        {
            texU = 0;
            for (col = 0; col < 17; col++)
            {
                if (pass != 0)
                {
                    pDiespr->Pos[col][row].vx = col * 30;
                    pDiespr->Pos[col][row].vz = row * 11;
                    dz = (pDiespr->Pos[col][row].vz += rcos(col << 12) >> 9);
                    pDiespr->Pos[col][row].vy = 530;
                    dx = 240 - col * 30;
                    dz = 88 - dz;
                    dist = SquareRoot0(dx * dx + dz * dz);
                    pDiespr->Dist[col][row] = dist;
                }
                if ((row != 0x10) && (col != 0x10))
                {
                    SetPolyGT4(poly);
                    poly->tpage = 0xB5;
                    poly->clut = 0x7FC0;
                    *(ULONG*)&poly->r0 = 0x3E202020;
                    *(ULONG*)&poly->r1 = 0x3E202020;
                    *(ULONG*)&poly->r2 = 0x3E202020;
                    *(ULONG*)&poly->r3 = 0x3E202020;
                    tileW = (col == 0xF) ? 0x0F : 0x10;
                    tileH = (row == 0xF) ? 0x03 : 0x04;
                    poly->u0 = texU;
                    poly->v0 = texV;
                    poly->u1 = tileW + texU;
                    poly->v1 = texV;
                    poly->u2 = texU;
                    poly->v2 = texV + tileH;
                    poly->u3 = tileW + texU;
                    poly->v3 = texV + tileH;
                    poly++;
                    texU += 16;
                }
            }
            texV += 4;
        }
    }

    pDiespr->Ctr = 0;
    pDiespr->Free = 0;
    pDiespr->Addpos = 0x0F;
    pDiespr->Addctr = 1;
    pDiespr->Move_start = SysFlag(SYS_DIE_BLOOD) ? 0x34 : 0x16;
}
