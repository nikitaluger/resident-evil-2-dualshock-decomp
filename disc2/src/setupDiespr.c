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

extern ULONG gSysFlag;
#define SysFlag(mask) (gSysFlag & (mask))
#define SYS_DIE_BLOOD (1UL << 8)

s32 cosQ12(s32);
SHORT isqrt(s32);
void initPolyGt4Packet(POLY_GT4 *);

#define rcos(x) cosQ12((x))
#define SquareRoot0(x) isqrt((x))
#define SetPolyGT4(p) initPolyGt4Packet((p))

/**
 * Builds the 17x17 sprite grid of the death/dissolve effect: for the second layer it
 * places each grid point (with a cosine ripple) and stores its distance from the screen
 * centre, fills one textured POLY_GT4 quad per cell, then resets the counters and picks
 * the move start according to the blood flag.
 */
void setupDiespr(void)
{
    SHORT gx;
    SHORT gy;
    SHORT layer;
    SHORT u;
    SHORT v;
    UCHAR du;
    UCHAR dv;
    POLY_GT4* pPoly;
    SHORT dx;
    SHORT dz;
    SHORT dist;

    for (layer = 0; layer < 2; layer++)
    {
        pPoly = &pDiespr->Pgt4[layer][0];
        v = 0;
        for (gy = 0; gy < 17; gy++)
        {
            u = 0;
            for (gx = 0; gx < 17; gx++)
            {
                if (layer != 0)
                {
                    pDiespr->Pos[gx][gy].vx = gx * 30;
                    pDiespr->Pos[gx][gy].vz = gy * 11;
                    dz = (pDiespr->Pos[gx][gy].vz += rcos(gx << 12) >> 9);
                    pDiespr->Pos[gx][gy].vy = 530;
                    dx = 240 - gx * 30;
                    dz = 88 - dz;
                    dist = SquareRoot0(dx * dx + dz * dz);
                    pDiespr->Dist[gx][gy] = dist;
                }
                if ((gy != 0x10) && (gx != 0x10))
                {
                    SetPolyGT4(pPoly);
                    pPoly->tpage = 0xB5;
                    pPoly->clut = 0x7FC0;
                    *(ULONG*)&pPoly->r0 = 0x3E202020;
                    *(ULONG*)&pPoly->r1 = 0x3E202020;
                    *(ULONG*)&pPoly->r2 = 0x3E202020;
                    *(ULONG*)&pPoly->r3 = 0x3E202020;
                    du = (gx == 0xF) ? 0x0F : 0x10;
                    dv = (gy == 0xF) ? 0x03 : 0x04;
                    pPoly->u0 = u;
                    pPoly->v0 = v;
                    pPoly->u1 = du + u;
                    pPoly->v1 = v;
                    pPoly->u2 = u;
                    pPoly->v2 = v + dv;
                    pPoly->u3 = du + u;
                    pPoly->v3 = v + dv;
                    pPoly++;
                    u += 16;
                }
            }
            v += 4;
        }
    }

    pDiespr->Ctr = 0;
    pDiespr->Free = 0;
    pDiespr->Addpos = 0x0F;
    pDiespr->Addctr = 1;
    pDiespr->Move_start = SysFlag(SYS_DIE_BLOOD) ? 0x34 : 0x16;
}
