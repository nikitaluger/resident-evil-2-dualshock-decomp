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

extern CELL *gTitlePrim[];
#define TitlePrim gTitlePrim[0]
extern UCHAR gCbufId[];
#define GCbuf gCbufId[0]
#define GpOt1 (*(ULONG **)(gCbufId - 0x3B4))

void setPrimSemiTrans(SPRT *p, s32 semi);
void addPrimToList(ULONG *ot, void *p);
#define SetSemiTrans(p, s) setPrimSemiTrans((p), (s))
#define AddPrim(ot, p) addPrimToList((ot), (void *)(p))

#define CELL_LOGO 30
#define TitleSp(cell) (TitlePrim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (TitlePrim[(cell)].Dm[GCbuf])

/* Builds the title-logo primitives: for the four logo cells it sets the RGB
 * channels to brightnessA, applies the requested semi-transparency and queues
 * the sprite plus its display-mask polygon into the ordering table; the fifth
 * cell is queued the same way with brightnessB. */
void drawTitleLogoPrim(ULONG brightnessA, ULONG brightnessB, LONG semiTrans)
{
    SPRT* prim;
    ULONG cellIndex;

    cellIndex = 0;
    do
    {
        prim = &TitleSp(cellIndex + CELL_LOGO);
        prim->r0 = prim->g0 = prim->b0 = brightnessA;
        SetSemiTrans(prim, semiTrans);
        AddPrim(GpOt1 + 2, prim);
        AddPrim(GpOt1 + 2, (void*)&TitleDm(cellIndex + CELL_LOGO));
        cellIndex++;
    } while (cellIndex < 4);
    prim = &TitleSp(CELL_LOGO + 4);
    prim->r0 = prim->g0 = prim->b0 = brightnessB;
    AddPrim(GpOt1 + 2, prim);
    AddPrim(GpOt1 + 2, (void*)&TitleDm(CELL_LOGO + 4));
}
