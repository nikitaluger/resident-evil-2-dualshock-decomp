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

extern CELL *D_80197038[];
#define TitlePrim D_80197038[0]
extern UCHAR gCbufId[];
#define GCbuf gCbufId[0]
#define GpOt1 (*(ULONG **)(gCbufId - 0x3B4))

void func_8008F9CC(SPRT *p, s32 semi);
void addPrimToList(ULONG *ot, void *p);
#define SetSemiTrans(p, s) func_8008F9CC((p), (s))
#define AddPrim(ot, p) addPrimToList((ot), (void *)(p))

#define CELL_LOGO 30
#define TitleSp(cell) (TitlePrim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (TitlePrim[(cell)].Dm[GCbuf])

void func_80195160(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
    SPRT* pPrim;
    ULONG cnt;

    cnt = 0;
    do
    {
        pPrim = &TitleSp(cnt + CELL_LOGO);
        pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
        SetSemiTrans(pPrim, Semi_trans);
        AddPrim(GpOt1 + 2, pPrim);
        AddPrim(GpOt1 + 2, (void*)&TitleDm(cnt + CELL_LOGO));
        cnt++;
    } while (cnt < 4);
    pPrim = &TitleSp(CELL_LOGO + 4);
    pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
    AddPrim(GpOt1 + 2, pPrim);
    AddPrim(GpOt1 + 2, (void*)&TitleDm(CELL_LOGO + 4));
}
