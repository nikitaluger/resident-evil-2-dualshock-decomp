/* identical to func_8002F3FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT X, Z; USHORT W, D; } BOX;
typedef struct
{
    ULONG tag;
    UCHAR code;
    UCHAR pad0[3];
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    UCHAR r1, g1, b1, pad1;
    SHORT x1, y1;
    UCHAR u1, v1;
    USHORT tpage;
    UCHAR r2, g2, b2, pad2;
    SHORT x2, y2;
    UCHAR u2, v2;
    UCHAR pad2b[2];
    UCHAR r3, g3, b3, pad3;
    SHORT x3, y3;
    UCHAR u3, v3;
    UCHAR pad3b[2];
} POLY_GT4;
typedef struct
{
    UCHAR pad0[0x20];
    POLY_GT4* pPacket2;
    UCHAR pad1[0x54 - 0x24];
    MATRIX Workm;
    SHORT Cdir_x, Cdir_y, Cdir_z;
    UCHAR pad2[0x10E - 0x7A];
    USHORT Type;
    UCHAR pad3[0x1F8 - 0x110];
} OBJ_MODEL_WORK;
typedef struct
{
    UCHAR pad0[0x38];
    LONG Pos_x, Pos_y, Pos_z;
} ENEMY_WORK;
typedef struct
{
    UCHAR pad0[0x44];
    ULONG Ot1[2][1024];
    UCHAR pad1[0x23F8 - 0x2044];
    UCHAR Cbuf_id;
} GLOBAL;
typedef struct
{
    POLY_GT4* pMizu_div;
    UCHAR Type, Cut_old, C_id, C_model_type, C_kind, Mizu_div_max, Mizu_div_ctr;
} SCE_PART;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern SCE_PART g_mizuPrimBase;
#define Sce g_mizuPrimBase
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
extern MATRIX gCameraMatrix;
#define GsWSMATRIX gCameraMatrix
extern UCHAR mizuU0[13][8];
extern UCHAR gMizuTypeRowOfs[];
extern USHORT gMizuCellMaskRows[];
#define Mizu_tbl gMizuTypeRowOfs
#define Mizu_struct_tbl gMizuCellMaskRows
#define Div_prim_coord mizuU0
#define ANGLE_MASK 0xFFF
#define MIZU_VX(n, k) *(LONG*)&Svec[n].vx = Dx + A1[k] * 100
#define MIZU_VZ(n, k) *(LONG*)&Svec[n].vz = Dz + A1[k] * 100
#define MIZU_CELL_ON(row, j) (*(row) & (0x8000 >> (j)))
#define Gte_rtps_cop2() gte_rtps_b()
#define Gte_rtpt_cop2() gte_rtpt_b()
typedef struct { ULONG addr : 24; ULONG len : 8; } P_TAG;
#define getaddr(p) (((P_TAG*)(p))->addr)
#define setaddr(p, a) (((P_TAG*)(p))->addr = (a))
#define addPrim(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (ULONG)(p)); }
VOID RotMatrix(SVECTOR* v, MATRIX* m);
VOID RotMatrixY(LONG ang, MATRIX* m);
VOID ApplyMatrixSV(MATRIX* m, SVECTOR* v, VECTOR* out);
ULONG checkPointInBox(VECTOR* p, BOX* q);
VOID ComposeMatrix(MATRIX* m0, MATRIX* m1, MATRIX* m2);
VOID GteSetRotMatrixWrapper(MATRIX* m);
VOID GteSetTransMatrixWrapper(MATRIX* m);
/**
 * Finds the water-grid cell under the target entity and replaces it with subdivided polygons projected
 * into the ordering table for that frame.
 */
VOID SubdivideMizuCellForTarget(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z, ENEMY_WORK* pEwork)
{
    LONG D0; // target cell index, later the cell's CLUT
    LONG D1; // running cell index, later the cell's texture page
    LONG D2; // count of occupied cells passed, i.e. the packet index
    LONG Dx; // target cell column, then its X origin in local space
    LONG Dz; // target cell row, then its Z origin in local space
    ULONG i;
    ULONG j;
    BOX Box;         // local-space bounds of the whole water grid
    VECTOR Vec1;     // target position in the water model's local space
    SVECTOR Svec[4]; // corners of the sub-polygon being projected
    MATRIX m;        // rotation, then the combined world-to-screen matrix
    MATRIX workm;    // water model's local-to-world matrix
    LONG otz[2];     // OTZ of the first corner (picks the OT slot) and of the other three
    POLY_GT4* pP0;   // original cell polygon, then the subdivision polygons
    USHORT* A0;      // cell-occupancy bitmask row (bit 15 = first cell)
    UCHAR* A1;       // current row of Div_prim_coord
    ULONG* A2;       // ordering table base for the active buffer
    ULONG* A3;       // ordering table slot receiving the polygon
    ULONG Mask;      // tag mask clearing the high byte (hides the cell)

    Box.W = (SHORT)(Size_x * 0x708 - 1);
    Box.X = 0;
    Box.Z = 0;
    Box.D = (SHORT)(Size_z * 0x708 - 1);

    // pEwork position in the water model's local space
    Svec[0].vx = (SHORT)(pEwork->Pos_x - pOwork->Workm.t[0]);
    Svec[0].vy = 0;
    Svec[0].vz = (SHORT)(pEwork->Pos_z - pOwork->Workm.t[2]);
    m = GsIDMATRIX;
    RotMatrixY(-pOwork->Cdir_y, &m);
    ApplyMatrixSV(&m, &Svec[0], &Vec1);

    if (checkPointInBox(&Vec1, &Box) == 0)
    {
        return;
    }

    // find the packet index of the cell under the target
    Dz = Vec1.vz / 1800;
    Dx = Vec1.vx / 1800;
    D0 = Dx + Dz * Size_x;
    D1 = 0;
    D2 = 0;
    A0 = &Mizu_struct_tbl[Mizu_tbl[pOwork->Type]];
    for (i = 0; i < Size_z; i++, A0++)
    {
        for (j = 0; j < Size_x; j++, D1++)
        {
            if (MIZU_CELL_ON(A0, j))
            {
                D2++;
            }
            if (D1 == D0)
            {
                goto loop_out;
            }
        }
    }
loop_out:
    D2--;
    if (MIZU_CELL_ON(A0, j) == 0)
    {
        return;
    }

    pP0 = (POLY_GT4*)pOwork->pPacket2;
    pP0 += G.Cbuf_id;
    pP0 += D2 * 2;
    if ((pP0->tag & 0x0C000000) == 0)
    {
        return;
    }
    if (Sce.Mizu_div_ctr >= Sce.Mizu_div_max)
    {
        return;
    }
    Mask = 0x00FFFFFF;

    Dx *= 1800;
    Dz *= 1800;
    D0 = pP0->clut;
    D1 = pP0->tpage;
    pP0->tag &= Mask; // hide the original cell

    m = GsIDMATRIX;
    pP0 = Sce.pMizu_div;
    pP0 += G.Cbuf_id;
    pP0 += Sce.Mizu_div_ctr * 26;
    Sce.Mizu_div_ctr++;

    RotMatrix((SVECTOR*)&pOwork->Cdir_x, &workm);
    workm.t[0] = pOwork->Workm.t[0];
    workm.t[1] = pOwork->Workm.t[1];
    workm.t[2] = pOwork->Workm.t[2];
    ComposeMatrix(&GsWSMATRIX, &workm, &m);
    GteSetRotMatrixWrapper(&m);
    GteSetTransMatrixWrapper(&m);

    A1 = Div_prim_coord[0];
    A2 = G.Ot1[G.Cbuf_id];
    for (i = 0; i < 13;)
    {
        // 32-bit stores: the low half is vx/vz, the high half lands in vy/pad
        MIZU_VX(0, 0);
        MIZU_VZ(0, 1);
        MIZU_VX(1, 2);
        gte_ldv0(&Svec[0]);
        MIZU_VZ(1, 3);
        Gte_rtps_cop2();
        MIZU_VX(2, 4);
        MIZU_VZ(2, 5);
        MIZU_VX(3, 6);
        MIZU_VZ(3, 7);
        gte_stsxy((LONG*)&pP0->x0);
        gte_stszotz(&otz[0]);
        gte_ldv3(&Svec[1], &Svec[2], &Svec[3]);
        pP0->clut = (USHORT)D0;
        pP0->tpage = (USHORT)D1;
        Gte_rtpt_cop2();
        A1 += 8;
        i++;
        gte_stsxy3((LONG*)&pP0->x1, (LONG*)&pP0->x2, (LONG*)&pP0->x3);
        gte_stszotz(&otz[1]);
        A3 = (ULONG*)(((otz[0] >> 3) << 2) + (LONG)A2); // slot = otz >> 3, unclamped
        addPrim(A3, pP0);
        pP0 += 2;
    }
}
