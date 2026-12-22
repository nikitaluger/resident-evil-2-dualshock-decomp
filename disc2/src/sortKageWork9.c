/* identical to sortKageWork9 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;
#define ONE 4096
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { ULONG tag; UCHAR r0,g0,b0,code; USHORT x0,y0; UCHAR u0,v0; USHORT clut; USHORT x1,y1; UCHAR u1,v1; USHORT tpage; USHORT x2,y2; UCHAR u2,v2; USHORT clut2; USHORT x3,y3; UCHAR u3,v3; USHORT pad; } POLY_FT4;
typedef struct KAGE_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT Half_x;
    SHORT Half_z;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    UCHAR Be_flg;
    UCHAR pad0;
    SHORT Dir_y;
    UCHAR pad1[2];
    VECTOR* pPos;
    POLY_FT4 Prim[2];
} KAGE_WORK;
typedef struct KAGE_WORK9
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT Half_x;
    SHORT Half_z;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    UCHAR Be_flg;
    UCHAR pad0;
    SHORT Dir_y;
    UCHAR pad1[2];
    VECTOR* pPos;
    KAGE_WORK* pKw_top;
} KAGE_WORK9;
typedef struct { INT dummy; } VCUT;
typedef struct
{
    UCHAR pad0[0x44];
    ULONG Ot1[2][1024];
    UCHAR pad1[0x2150 - 0x2044];
    VCUT* Cccut;
    UCHAR pad2[0x23F8 - 0x2154];
    UCHAR Cbuf_id;
    UCHAR pad3[0x2424 - 0x23F9];
    KAGE_WORK9 Kage9[5];
} GLOBAL_S;
extern GLOBAL_S gGpuWork;
#define G gGpuWork
extern MATRIX gCameraMatrix;
#define GsWSMATRIX gCameraMatrix
typedef struct { ULONG addr : 24; ULONG len : 8; } P_TAG;
#define getaddr(p) (((P_TAG*)(p))->addr)
#define setaddr(p, a) (((P_TAG*)(p))->addr = (a))
#define addPrim(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (ULONG)(p)); }
SHORT RotMatrixY();
void ComposeMatrix();
void GteSetRotMatrixWrapper();
void GteSetTransMatrixWrapper();
ULONG CheckPointInVcutArea(VECTOR* p, VCUT* cp);
ULONG gteProject4Points(SVECTOR*, SVECTOR*, SVECTOR*, SVECTOR*, LONG*, LONG*, LONG*, LONG*, LONG*, LONG*);
/**
 * Builds and submits the 3x3 shadow-tile primitives for each active Kage9 slot: transforms the slot
 * into world/screen space, skips slots outside the camera cut, and links visible POLY_FT4 tiles into
 * the OT.
 */
VOID sortKageWork9(VOID)
{
    MATRIX Tm;                   // local matrix: RotY(Dir_y), position as translation
    MATRIX Tm1;                  // world matrix, GsWSMATRIX * Tm
    SVECTOR P0;                  // tile corner 0, set per tile
    SVECTOR P1;                  // tile corner 1, set per tile
    SVECTOR P2;                  // tile corner 2, set per tile
    SVECTOR P3;                  // tile corner 3, set per tile
    register SHORT Half_x;       // pKw->Half_x
    register LONG x0;            // outer quad left x
    register LONG x1;            // one third of the way across x
    register LONG x2;            // two thirds of the way across x
    register LONG x3;            // outer quad right x
    register LONG z0;            // outer quad +Half_z edge
    register LONG z1;            // one third of the way across z
    register LONG z2;            // two thirds of the way across z
    register LONG z3;            // outer quad -Half_z - 2 edge
    register ULONG otz;          // ordering-table depth of the tile
    ULONG p;                     // RotAverage4 output slot, passed twice as a dummy
    ULONG* ot;                   // ordering table of the current buffer (G.Ot1[Cbuf_id])
    ULONG i;                     // slots left (5)
    register ULONG j;            // tile index, counts down from 9
    register KAGE_WORK9* pKw;    // slot cursor
    VECTOR Tv0;                  // shadow position (Tm.t) for the Hit_ck_point4 clip test
    register KAGE_WORK* pK;      // tile cursor (pKw->pKw_top)
    register POLY_FT4* pFt4;     // primitive of the tile

    i = 5;
    pKw = G.Kage9;
    ot = (ULONG*)G.Ot1[G.Cbuf_id];

    for (;;)
    {
        if (pKw->Be_flg & 4)
        {
            *(LONG*)&Tm.m[0][0] = ONE;
            *(LONG*)&Tm.m[0][2] = 0;
            *(LONG*)&Tm.m[1][1] = ONE;
            *(LONG*)&Tm.m[2][0] = 0;
            *(LONG*)&Tm.m[2][2] = ONE;
            RotMatrixY(pKw->Dir_y, &Tm);
            Tm.t[0] = pKw->Pos_x;
            Tm.t[1] = pKw->Pos_y;
            Tm.t[2] = pKw->Pos_z;
            ComposeMatrix(&GsWSMATRIX, &Tm, &Tm1);
            GteSetRotMatrixWrapper(&Tm1);
            GteSetTransMatrixWrapper(&Tm1);

            Half_x = pKw->Half_x;

            *(LONG*)&P0.vx = (USHORT)~Half_x - 1;
            P0.vz = pKw->Half_z;
            *(LONG*)&P1.vx = Half_x;
            P1.vz = pKw->Half_z;
            *(LONG*)&P2.vx = (USHORT)~Half_x - 1;
            P2.vz = ~pKw->Half_z - 1;
            *(LONG*)&P3.vx = Half_x;
            P3.vz = P2.vz;

            x0 = P0.vx;
            z0 = P0.vz;
            x3 = P3.vx;
            z3 = P3.vz;
            x1 = (x3 - x0) / 3 + x0;
            z1 = (z3 - z0) / 3 + z0;
            x2 = (x3 - x0) / 3 * 2 + x0;
            z2 = (z3 - z0) / 3 * 2 + z0;

            Tv0 = *(VECTOR*)Tm.t;
            pK = pKw->pKw_top;

            if (CheckPointInVcutArea(&Tv0, G.Cccut))
            {
                j = 9;
                do
                {
                    switch (j)
                    {
                    case 3:
                        P0.vx = x0; P0.vz = z2; P1.vx = x1; P1.vz = z2;
                        P3.vx = x1; P3.vz = z3; P2.vx = x0; P2.vz = z3;
                        break;
                    case 6:
                        P0.vx = x0; P0.vz = z1; P1.vx = x1; P1.vz = z1;
                        P3.vx = x1; P3.vz = z2; P2.vx = x0; P2.vz = z2;
                        break;
                    case 1: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2; break;
                    case 4: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2; break;
                    case 7: P0.vx = x2; P1.vx = x3; P3.vx = x3; P2.vx = x2;
                        break;
                    case 2: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1; break;
                    case 5: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1; break;
                    case 8: P0.vx = x1; P1.vx = x2; P3.vx = x2; P2.vx = x1;
                        break;
                    case 9:
                        P0.vx = x0; P0.vz = z0; P1.vx = x1; P1.vz = z0;
                        P3.vx = x1; P3.vz = z1; P2.vx = x0; P2.vz = z1;
                    }

                    pFt4 = &pK->Prim[G.Cbuf_id];
                    otz = gteProject4Points(&P0, &P1, &P2, &P3, (LONG*)&pFt4->x0, (LONG*)&pFt4->x1,
                        (LONG*)&pFt4->x2, (LONG*)&pFt4->x3, (LONG*)&p, (LONG*)&p);

                    if (otz >= 0x20)
                    {
                        otz -= 0x20;
                    }
                    if (otz >= 0x2000)
                    {
                        otz = 0x1FFF;
                    }

                    addPrim(ot + (otz >> 3), pFt4);

                    pK++;
                } while (--j);
            }
            pKw++;
        }
        else
        {
            pKw++;
        }
        if (!--i)
        {
            break;
        }
    }
}
