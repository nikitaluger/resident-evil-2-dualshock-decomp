typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct
{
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

typedef struct SPRITEGp
{
    UCHAR U;
    UCHAR V;
    SCHAR Ofsx;
    SCHAR Ofsy;
} SPRITEGp;

typedef struct ESP_WORK
{
    UCHAR Routine0;
    UCHAR Routine1;
    UCHAR Free0;
    UCHAR Free1;
    USHORT Transx;
    USHORT Transy;
    SCHAR Add_x;
    SCHAR Add_y;
    SCHAR Add_z;
    UCHAR Free2;
    SHORT Speed_x;
    SHORT Speed_y;
    SHORT Speed_z;
    USHORT Free3;
    USHORT Free4;
    USHORT Free5;
    USHORT Be_flg;
    UCHAR Wk_no;
    SCHAR Padd0;
    UCHAR Id;
    UCHAR Id2;
    UCHAR Type;
    UCHAR Mov_cnt;
    UCHAR Anm_time;
    UCHAR Anm_cnt;
    SHORT DirY;
    SHORT Mov_x;
    SHORT Mov_y;
    SHORT Mov_z;
    USHORT Tpage;
    SHORT Hot_x;
    SHORT Hot_y;
    SHORT Hot_z;
    USHORT Clut;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    USHORT Mag;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Padd1;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    SHORT Padd2;
    SHORT m[3][3];
    SHORT Padd3;
    LONG t[3];
    MATRIX* pMat;
    void* pAnmseq;
    SPRITEGp* pSprg;
    void* pMoveseq;
} ESP_WORK;

#define DIV_S(res, num, den) ((res) = (num) / (den))
#define DIV_U(res, num, den) ((res) = (num) / (den))

/**
 * Projects an ESP effect position with the GTE and emits one FT4 sprite primitive per sprite piece,
 * applying the effect's magnification, offsets, CLUT and tpage, then links each primitive into the
 * ordering-table bucket chosen by the projected depth.
 */
VOID EspDrawBillboardSprites(POLY_FT4* pPoly, ESP_WORK* pEsp, ULONG defSize, ULONG sprCount, LONG projection, ULONG* pOt, ULONG clarity, ULONG sprgOffset)
{
    register SPRITEGp* pSpGp;
    register LONG Xsize;
    register LONG Ysize;
    register LONG Def_size_s;
    LONG D0;
    LONG D1;
    register LONG D2;
    register LONG D3;
    register ULONG Clut;
    register ULONG Tpage;
    register LONG Hot_x;
    register LONG Hot_y;
    register ULONG Mag_x;
    register ULONG Mag_y;
    register ULONG* pOtEntry;

    gte_ldv0((SVECTOR*)&pEsp->Pos_x);
    Def_size_s = (LONG)defSize << 8;
    D3 = pEsp->Mag;
    gte_rtps_b();
    gte_nop();
    D2 = (LONG)defSize * D3 * projection;
    D0 = sprCount;
    pSpGp = pEsp->pSprg + sprgOffset;
    Clut = (ULONG)pEsp->Clut << 16;
    Tpage = (ULONG)pEsp->Tpage << 16;
    gte_stsz((LONG*)&D1);
    D3 = (LONG)pPoly;
    if ((D1 >> 9) == 0)
    {
        return;
    }
    if ((ULONG)D1 > 0x7FFF)
    {
        D1 = 32767;
    }
    pOtEntry = pOt + (D1 >> 5);

loop_addprim:
    *(ULONG*)D3 = (*pOtEntry & 0xFFFFFF) | 0x9000000;
    *pOtEntry = (ULONG)D3 & 0xFFFFFF;
    D3 += 40;
    if (--D0)
    {
        goto loop_addprim;
    }

    gte_stsxy((LONG*)&D0);
    Hot_x = D0 << 16;
    Hot_y = D0 & 0xFFFF0000;
    DIV_S(D0, D2, D1 << 4);
    Xsize = D0 * pEsp->Transx;
    Ysize = D0 * pEsp->Transy;
    DIV_U(Mag_x, (ULONG)Xsize, defSize);
    DIV_U(Mag_y, (ULONG)Ysize, defSize);
    if (Mag_x > 0x1FFFF)
    {
        defSize--;
    }
    if (Mag_y > 0x1FFFF)
    {
        Def_size_s -= 256;
    }

loop_start:
    pPoly->code = clarity;
    D2 = pSpGp->Ofsx;
    D3 = pSpGp->Ofsy;
    D0 = Hot_x + D2 * Mag_x;
    D1 = Hot_y + D3 * Mag_y;
    D2 = D0 + Xsize;
    D3 = D1 + Ysize;
    D0 = (ULONG)D0 >> 16;
    D1 &= 0xFFFF0000;
    D2 = (ULONG)D2 >> 16;
    D3 &= 0xFFFF0000;
    *(LONG*)&pPoly->x0 = D0 | D1;
    *(LONG*)&pPoly->x1 = D2 | D1;
    *(LONG*)&pPoly->x2 = D0 | D3;
    *(LONG*)&pPoly->x3 = D2 | D3;
    D0 = pSpGp->U;
    D1 = (LONG)pSpGp->V << 8;
    D2 = D0 + defSize;
    D3 = D1 + Def_size_s;
    *(LONG*)&pPoly->u0 = D0 | D1 | Clut;
    *(LONG*)&pPoly->u1 = D2 | D1 | Tpage;
    *(LONG*)&pPoly->u2 = D0 | D3;
    *(LONG*)&pPoly->u3 = D2 | D3;
    pPoly++;
    pSpGp++;
    if (--sprCount)
    {
        goto loop_start;
    }
}
