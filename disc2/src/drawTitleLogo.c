typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef long LONG;
typedef short SHORT;

typedef struct {
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT w, h;
} SPRT;

typedef struct {
    SPRT Sp[2];
    UCHAR Dm[2][0xC];
} CELL;

extern CELL *g_titlePrimData[];
#define TitlePrim g_titlePrimData[0]
extern UCHAR gDrawBufferId[];
#define GCbuf gDrawBufferId[0]
#define GpOt1 (*(ULONG **)(gDrawBufferId - 0x3B4))

void setSemiTrans(SPRT *p, s32 semi);
void addPrimitive(ULONG *ot, void *p);
#define SetSemiTrans(p, s) setSemiTrans((p), (s))
#define AddPrim(ot, p) addPrimitive((ot), (void *)(p))

#define CELL_LOGO 30
#define TitleSp(cell) (TitlePrim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (TitlePrim[(cell)].Dm[GCbuf])

/**
 * Draws the logo cells of the title screen.  For the first four logo cells it
 * sets the sprite RGB to colorA, applies the requested semi-transparency and
 * queues both the sprite and its DMA packet on the title ordering table; the
 * fifth cell uses colorB.
 */
void drawTitleLogo(ULONG colorA, ULONG colorB, LONG semiTrans)
{
    SPRT* pPrim;
    ULONG cellIndex;

    cellIndex = 0;
    do
    {
        pPrim = &TitleSp(cellIndex + CELL_LOGO);
        pPrim->r0 = pPrim->g0 = pPrim->b0 = colorA;
        SetSemiTrans(pPrim, semiTrans);
        AddPrim(GpOt1 + 2, pPrim);
        AddPrim(GpOt1 + 2, (void*)&TitleDm(cellIndex + CELL_LOGO));
        cellIndex++;
    } while (cellIndex < 4);
    pPrim = &TitleSp(CELL_LOGO + 4);
    pPrim->r0 = pPrim->g0 = pPrim->b0 = colorB;
    AddPrim(GpOt1 + 2, pPrim);
    AddPrim(GpOt1 + 2, (void*)&TitleDm(CELL_LOGO + 4));
}
