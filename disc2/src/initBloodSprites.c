typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long ULONG;

/* Free-size textured quad (Psy-Q POLY_FT4). */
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

/* Blood-drop sprite bank inside the death-demo sprite area. */
typedef struct {
    UCHAR pad[0x7354];
    POLY_FT4 Blood[3][2][16][8];
} DIESPR;

typedef struct {
    UCHAR pad[0x208];
    DIESPR *base;
} DiedemoCamera;

extern DiedemoCamera gDiedemoCamera;

void setPolyFt4(POLY_FT4*);
#define FT4_CODE 0x2C000000

/** Builds the blood-splatter sprite packets used by the death demo: for each
 *  of the 3x2 sheets it lays out a 16-row by 8-column grid of 32x8 textured
 *  quads, giving every packet its tpage, clut, colour and atlas UVs. */
void initBloodSprites(void)
{
    SHORT col;
    SHORT row;
    SHORT sheet;
    SHORT layer;
    UCHAR cellW;
    UCHAR cellH;
    SHORT u;
    SHORT v;
    POLY_FT4* pPacket;

    for (layer = 0; layer < 3; layer++)
    {
        for (sheet = 0; sheet < 2; sheet++)
        {
            v = 64;
            pPacket = &gDiedemoCamera.base->Blood[layer][sheet][0][0];
            for (row = 0; row < 16; row++)
            {
                u = 0;
                for (col = 0; col < 8; col++)
                {
                    setPolyFt4(pPacket);
                    pPacket->tpage = 0x95;
                    pPacket->clut = 0x7FC0;
                    *(ULONG*)&pPacket->r0 = FT4_CODE;
                    cellW = (col == 7) ? 0x1F : 0x20;
                    cellH = (row == 15) ? 7 : 8;
                    pPacket->u0 = u;
                    pPacket->v0 = v;
                    pPacket->u1 = cellW + u;
                    pPacket->v1 = v;
                    pPacket->u2 = u;
                    pPacket->v2 = v + cellH;
                    pPacket->u3 = cellW + u;
                    pPacket->v3 = v + cellH;
                    pPacket++;
                    u += 32;
                }
                v += 8;
            }
        }
    }
}
