typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;
typedef struct { LONG vx; LONG vy; LONG vz; LONG pad; } VECTOR;

typedef struct {
    SHORT m[3][3];
    SHORT pad_m;
    LONG t[3];
} MATRIX;

typedef struct {
    ULONG tag;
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

typedef struct KAGE_WORK {
    SHORT Off_x;
    SHORT Off_z;
    SHORT Half_x;
    SHORT Half_z;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    UCHAR Be_flg;
    UCHAR pad0f;
    SHORT Dir_y;
    VECTOR* pPos;
    POLY_FT4 Prim[2];
} KAGE_WORK;

typedef struct VCUT { UCHAR dummy; } VCUT;

typedef struct {
    u8 pad0[0x44];
    ULONG Ot1[2][1024];
    u8 pad2044[0x2150 - 0x2044];
    VCUT *Cccut;
    u8 pad2154[0x23F8 - 0x2154];
    UCHAR Cbuf_id;
    u8 pad23F9[0x24B0 - 0x23F9];
    KAGE_WORK Kage[50];
} GLOBAL_WORK;

extern GLOBAL_WORK D_800CC1A0;
#define G D_800CC1A0
extern MATRIX D_800DCB60;
#define D_800DCB60 D_800DCB60

VOID func_8008E86C(SHORT, MATRIX*);
VOID func_8002CEB0(MATRIX*, MATRIX*, MATRIX*);
VOID func_8008DCEC(MATRIX*);
VOID func_8008DD7C(MATRIX*);
ULONG func_8002C83C(VECTOR*, VCUT*);

#define ONE 0x1000
#define addPrim(ot, p) \
    ({ gte_decl_szv_v0(_o); \
       _o = ((*(ot) & 0x00FFFFFF) & (*(ot) | 0x00FFFFFF)); \
       (p)->tag = ((p)->tag & 0xFF000000) | _o; \
       *(ot) = (*(ot) & 0xFF000000) | ((ULONG)(p) & 0x00FFFFFF); })

/**
 * Transforms active shadow (kage) work entries into screen-space FT4 primitives and links visible ones
 * into the OT.
 */
VOID func_8001699C(VOID)
{
    MATRIX Mx;
    MATRIX M2;
    SVECTOR P0;
    SVECTOR P1;
    SVECTOR P2;
    SVECTOR P3;
    ULONG Otz;
    ULONG* otBase;
    ULONG count;
    ULONG* x0;
    ULONG* x1;
    ULONG* x2;
    KAGE_WORK* kage;
    VECTOR Pos;
    POLY_FT4* prim;
    VCUT* Cccut;
    LONG halfX;

    count = 50;

    kage = G.Kage;
    otBase = G.Ot1[G.Cbuf_id];
    Cccut = G.Cccut;

    for (;;)
    {
        if ((kage->Be_flg & 4) != 0)
        {
            if (!(kage->Be_flg & 8))
            {
                *(LONG*)&Mx.m[0][0] = ONE;
                *(LONG*)&Mx.m[0][2] = 0;
                *(LONG*)&Mx.m[1][1] = ONE;
                *(LONG*)&Mx.m[2][0] = 0;
                *(LONG*)&Mx.m[2][2] = ONE;
                func_8008E86C(kage->Dir_y, &Mx);
                Mx.t[0] = kage->Pos_x;
                Mx.t[1] = kage->Pos_y;
                Mx.t[2] = kage->Pos_z;
                func_8002CEB0(&D_800DCB60, &Mx, &M2);
                func_8008DCEC(&M2);
                func_8008DD7C(&M2);

                halfX = kage->Half_x;
                *(LONG*)&P0.vx = ~halfX - 1;
                P0.vz = kage->Half_z;
                *(LONG*)&P1.vx = halfX;
                P1.vz = kage->Half_z;
                *(LONG*)&P2.vx = *(LONG*)&P0.vx;
                P2.vz = ~kage->Half_z - 1;
                *(LONG*)&P3.vx = *(LONG*)&P1.vx;
                P3.vz = P2.vz;

                Pos = *(VECTOR*)Mx.t;
                prim = &kage->Prim[G.Cbuf_id];

                if (func_8002C83C(&Pos, Cccut))
                {
                    gte_ldv3(&P0, &P1, &P2);
                    x0 = (ULONG*)&prim->x0;
                    x1 = (ULONG*)&prim->x1;
                    gte_rtpt_b();
                    x2 = (ULONG*)&prim->x2;
                    gte_stsxy3(x0, x1, x2);
                    gte_ldv0(&P3);
                    gte_rtps();
                    x0 = (ULONG*)&prim->x3;
                    gte_stsxy(x0);
                    gte_avsz4();
                    gte_stotz(&Otz);

                    if ((ULONG)(-(-Otz + 0x2000UL) + 0x2000UL) >= 0x2000)
                    {
                        Otz = 0x1FFF;
                    }

                    addPrim(otBase + (Otz >> 3), prim);
                }
            }
        }
        kage++;
        if (!--count)
        {
            break;
        }
    }
}
