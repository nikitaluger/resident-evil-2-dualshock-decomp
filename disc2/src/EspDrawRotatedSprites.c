/* identical to func_80078174 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned int ULONG;
typedef int LONG;
#define VOID void

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;

typedef struct {
    u32 tag;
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
    UCHAR U;
    UCHAR V;
    SCHAR Ofsx;
    SCHAR Ofsy;
} SPRITEGp;

typedef struct ESP_WORK {
    UCHAR Routine0, Routine1, Free0, Free1;
    USHORT Transx, Transy;
    SCHAR Add_x, Add_y, Add_z;
    UCHAR Free2;
    SHORT Speed_x, Speed_y, Speed_z;
    USHORT Free3, Free4, Free5, Be_flg;
    UCHAR Wk_no;
    SCHAR Padd0;
    UCHAR Id, Id2, Type, Mov_cnt, Anm_time, Anm_cnt;
    SHORT DirY, Mov_x, Mov_y, Mov_z;
    USHORT Tpage;
    SHORT Hot_x, Hot_y, Hot_z;
    USHORT Clut;
    SHORT Pos_x, Pos_y, Pos_z;
    USHORT Mag;
    SHORT Old_x, Old_y, Old_z, Padd1, Cdir_x, Cdir_y, Cdir_z, Padd2;
    SHORT m[3][3];
    SHORT Padd3;
    LONG t[3];
    void *pMat, *pAnmseq;
    SPRITEGp *pSprg;
    void *pMoveseq;
} ESP_WORK;

/**
 * Draws nSpr scaled and rotated four-corner sprites for an ESP effect: each corner is projected with
 * the GTE, packed as an FT4 polygon with the effect's CLUT/texture page, and linked into the ordering
 * table bucket for its depth. Returns early when a sprite projects to depth zero.
 */
VOID EspDrawRotatedSprites(register POLY_FT4* pP, register ESP_WORK* pEff, register ULONG Def_size, register ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset)
{
    register SPRITEGp* pSpGp;
    register LONG D0;
    register LONG D1;
    register LONG D2;
    register LONG D3;
    register ULONG Clut;
    register ULONG Tpage;
    ULONG Otz;
    SVECTOR Svec[4];
    register ULONG* pOtEntry;
    register LONG Mag_x;
    register LONG Mag_y;
    register LONG Size_x;
    register LONG Size_y;

    pSpGp = pEff->pSprg + pG_offset;

    Clut = pEff->Clut << 16;
    Tpage = pEff->Tpage << 16;
    Projection >>= 4;

    D1 = pEff->Mag * Projection;
    Mag_x = (D1 * pEff->Transx) >> 12;
    Mag_y = (D1 * pEff->Transy) >> 12;
    Size_x = (Def_size * Mag_x) >> 12;
    Size_y = (Def_size * Mag_y) >> 12;
    Def_size--;

    Svec[0].vz = 0;
    Svec[1].vz = 0;
    Svec[2].vz = 0;
    Svec[3].vz = 0;

loop_start:
    D0 = (pSpGp->Ofsx * Mag_x) >> 12;
    D1 = (pSpGp->Ofsy * Mag_y) >> 12;

    Svec[0].vx = D0;
    Svec[0].vy = D1;

    gte_ldv0(&Svec[0]);

    D2 = D0 + Size_x;
    D3 = D1 + Size_y;

    gte_rtps_b();

    Svec[1].vx = D2;
    Svec[1].vy = D1;
    Svec[2].vx = D0;
    Svec[2].vy = D3;
    Svec[3].vx = D2;
    Svec[3].vy = D3;

    D0 = pSpGp->U;
    D1 = pSpGp->V << 8;
    D2 = D0 + Def_size;
    D3 = D1 + (Def_size << 8);

    gte_stsxy((LONG*)&pP->x0);
    gte_stszotz((LONG*)&Otz);
    gte_ldv3(&Svec[1], &Svec[2], &Svec[3]);

    if (Otz >= 0x2000)
    {
        Otz = 0x1FFF;
    }

    gte_rtpt_b();

    if ((Otz >> 7) == 0)
    {
        return;
    }
    *(LONG*)&pP->u0 = D0 | D1 | Clut;
    *(LONG*)&pP->u1 = D2 | D1 | Tpage;
    *(LONG*)&pP->u2 = D0 | D3;
    *(LONG*)&pP->u3 = D2 | D3;
    pP->code = H_clarity;

    pOtEntry = pOt + (Otz >> 3);
    pP->tag = (*pOtEntry & 0xFFFFFF) | 0x09000000;
    *pOtEntry = (ULONG)pP & 0xFFFFFF;

    pSpGp++;

    gte_stsxy3((LONG*)&pP->x1, (LONG*)&pP->x2, (LONG*)&pP->x3);
    pP++;
    if (--nSpr)
    {
        goto loop_start;
    }
}
