typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_TYPE_MOVE 0x7
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_BE_ANIM 0x0001
#define ESP_BE_MOVE 0x0002
#define ESP_BE_SPAWN (ESP_BE_RUN | ESP_BE_DRAW)
#define ESP_BE_DRAW (ESP_BE_ACTIVE | ESP_BE_DISP)
#define ESP_BE_RUN (ESP_BE_MOVE | ESP_BE_ANIM)
#define ESP_BE_ACTIVE 0x8000
#define ESP_BE_DISP 0x2000
#define ESP_BE_FREE 0
#define ESP_WK_ROOT 0
#define ESP_BE_SEMI 0x1000
#define ESP_BE_ROT3D 0x0200
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct MSEQUENCE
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
} MSEQUENCE;
typedef struct SSEQUENCE
{
    UCHAR pGp;
    UCHAR nSpr;
    UCHAR Time;
    UCHAR Twh;
    SHORT Hotx;
    SHORT Hoty;
} SSEQUENCE;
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
    SSEQUENCE* pAnmseq;
    SPRITEGp* pSprg;
    MSEQUENCE* pMoveseq;
} ESP_WORK;
typedef struct ESP_DATA_HDR
{
    USHORT Ndat;
    USHORT Unk_02;
    USHORT Clut;
    USHORT Tpage;
    SSEQUENCE Anmseq[1];
} ESP_DATA_HDR;
typedef struct ESP_BODY_W
{
    ULONG w[(sizeof(ESP_WORK) - sizeof(MSEQUENCE)) / 4];
} ESP_BODY_W;
extern ULONG* pEspdt[64];
#define pEspdt pEspdt
extern ULONG* pEspmv[64];
#define pEspmv pEspmv
extern ESP_WORK gEspSlots[96];
#define Esp gEspSlots
#define EspData(pData) ((ESP_DATA_HDR*)(pData))
#define EspWork(m) (*(ULONG*)&(m))
#define EspCopy(e) do { ((ULONG*)(e))[0] = ((ULONG*)(e)->pMoveseq)[0]; ((ULONG*)(e))[1] = ((ULONG*)(e)->pMoveseq)[1]; ((ULONG*)(e))[2] = ((ULONG*)(e)->pMoveseq)[2]; ((ULONG*)(e))[3] = ((ULONG*)(e)->pMoveseq)[3]; ((ULONG*)(e))[4] = ((ULONG*)(e)->pMoveseq)[4]; ((ULONG*)(e))[5] = ((ULONG*)(e)->pMoveseq)[5]; } while (0)

typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct RCUT
{
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;
typedef struct VCUT
{
    UCHAR Be_flg;
    UCHAR nFloor;
    UCHAR Fcut;
    UCHAR Tcut;
    SHORT Xz[4][2];
} VCUT;
typedef struct ROOM_WORK
{
    UCHAR pad0[0x24];
    RCUT* pRcut;
    UCHAR pad28[0x3C];
    RCUT Cut[1];
} ROOM_WORK;
typedef struct POLY_FT4
{
    ULONG tag;
    UCHAR r0, g0, b0, code;
    USHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT x1, y1;
    UCHAR u1, v1;
    USHORT tpage;
    USHORT x2, y2;
    UCHAR u2, v2;
    USHORT clut2;
    USHORT x3, y3;
    UCHAR u3, v3;
    USHORT tpage2;
} POLY_FT4;
typedef struct TRANS
{
    POLY_FT4 Prim_poly_ft4[2][384];
    POLY_FT4* pPoly_ft4_keep;
} TRANS;
typedef struct SAVE_DATA_PART
{
    UCHAR pad[0x238];
    SHORT gCutNo;
} SAVE_DATA_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x44];
    ULONG Ot1[2][1024];
    UCHAR pad1[0x213C - 0x2044];
    ROOM_WORK* gCurrentRoom;
    UCHAR pad2[0x2150 - 0x2140];
    VCUT* Cccut;
    UCHAR pad3[0x23F8 - 0x2154];
    UCHAR Cbuf_id;
    UCHAR pad4[0x3995 - 0x23F9];
    UCHAR Mirror_flg;
    UCHAR pad5[0x39F0 - 0x3996];
    ULONG Status_flg;
    UCHAR pad6[0x8400 - 0x39F4];
    SAVE_DATA_PART SaveData;
} GLOBAL;
extern TRANS gPrimFt4Pool;
#define Trans gPrimFt4Pool
extern GLOBAL gGame;
#define G gGame
extern MATRIX GsWSMATRIX;
#define GsWSMATRIX GsWSMATRIX
extern MATRIX gMirrorWsMatrix;
#define GsMWSMATRIX gMirrorWsMatrix
#define FOCAL_PIXELS(view_r) ((view_r) >> 7)
#define StatFlag(mask) (G.Status_flg & (mask))
#define STAT_MIRROR_MATRIX (1UL << 16)
#define gte_SetRotTransMatrix(m) { gte_SetRotMatrix(m); gte_SetTransMatrix(m); }
ULONG Hit_ck_point4(VECTOR* p, VCUT* cp);
ULONG checkMirrorCutPlane(RCUT* pV0, UCHAR flg, VECTOR* pos);
VOID espDrawSprites(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);
VOID drawEspEffectSprites(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);
VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2);
MATRIX* RotMatrix(SVECTOR* v, MATRIX* m);
VOID SetRotMatrix(MATRIX* m);
VOID SetTransMatrix(MATRIX* m);
/**
 * Draws active ESP sprite effects into the current ordering table, handling 2D/3D-rotated sprites and
 * mirror rendering, and advances the FT4 primitive buffer pointer.
 */
VOID EspDrawEffects(VOID)
{
    register POLY_FT4* pP;       // next free quad in this frame's buffer
    register POLY_FT4* pP_limit; // end of this frame's buffer; reused to rebuild the keep pointer
    register ESP_WORK* pEff;     // effect being drawn, walked down from Esp[96]
    register SSEQUENCE* pAseq;   // current animation frame of the effect
    VCUT* pCcut;                 // current camera cut, for the visibility test
    register ULONG nSpr;         // sprite count of the frame
    ULONG* pOt;                  // ordering table of the current draw buffer
    LONG Proj;                   // projection distance from the cut's ViewR
    register ULONG D0;           // scratch: buffer index, effect X, then packet code (0x2E semi-trans, 0x2C opaque)
    register ULONG D1;           // scratch: effect Y, then default sprite size (Twh)
    register ULONG D2;           // scratch: effect Z, then sprite geometry offset (pGp)
    register ULONG Be_flg;       // copy of the effect's Be_flg
    ULONG Flg;                   // nonzero while the GTE holds an effect or mirror matrix instead of GsWSMATRIX; read before first set
    MATRIX m;                    // effect matrix composed with the world matrix
    MATRIX workm;                // effect position, then its rotation matrix
    MATRIX workm2;               // effect local matrix
    VECTOR Vec;                  // effect position for the mirror visibility test
    ULONG cbuf_id_code;          // XOR-encoded address of G.Cbuf_id
    ULONG prim_offset;           // byte offset of this frame's buffer in Trans.Prim_poly_ft4
    ULONG view_r;                // ViewR of the current cut
    ULONG ot_offset;             // byte offset of this frame's ordering table in G
    ULONG g_addr;                // address of G
    ULONG ws_matrix_code;        // XOR-encoded address of GsWSMATRIX

    pP = Trans.pPoly_ft4_keep;

    cbuf_id_code = ((ULONG)&G.Cbuf_id + 0x20000UL) ^ (ULONG)&Esp[96];
    D0 = *(UCHAR*)((cbuf_id_code ^ (ULONG)&Esp[96]) - 0x20000UL);
    prim_offset = D0 << 4;
    prim_offset -= D0;
    prim_offset <<= 10;
    pP_limit = (POLY_FT4*)((ULONG)&Trans.Prim_poly_ft4[0][384] + prim_offset);

    view_r = (G.gCurrentRoom)->Cut[G.SaveData.gCutNo].ViewR;
    Proj = FOCAL_PIXELS(view_r);

    pCcut = G.Cccut;
    ot_offset = D0 * sizeof(G.Ot1[0]);
    ot_offset += (ULONG)&((GLOBAL*)0)->Ot1;
    g_addr = (ULONG)&G;
    pOt = (ULONG*)(g_addr + ot_offset);

    pEff = &Esp[96];

    SetRotMatrix(&GsWSMATRIX);
    ws_matrix_code = ((ULONG)&GsWSMATRIX + 0x10000UL) ^ (ULONG)pEff;
    SetTransMatrix((MATRIX*)((ws_matrix_code ^ (ULONG)pEff) - 0x10000UL));

loop_start:
    pEff--;
    D0 = pEff->Pos_x;
    D1 = pEff->Pos_y;
    D2 = pEff->Pos_z;
    workm.t[0] = D0;
    workm.t[1] = D1;
    do
    {
        workm.t[2] = D2;
        Be_flg = pEff->Be_flg;
        pAseq = pEff->pAnmseq + pEff->Anm_cnt;
        nSpr = (ULONG)pAseq->nSpr;
        if ((Be_flg & ESP_BE_DRAW) != ESP_BE_DRAW)
        {
            goto loop_check;
        }
    } while (0);
    if (Hit_ck_point4((VECTOR*)workm.t, pCcut) == 0 || nSpr == 0)
    {
        goto loop_check;
    }

    if ((Be_flg & ESP_BE_SEMI) != 0)
    {
        D0 = 0x2E;
    }
    else
    {
        D0 = 0x2C;
    }
    D1 = (ULONG)pAseq->Twh;
    D2 = (ULONG)pAseq->pGp;
    if ((Be_flg & ESP_BE_ROT3D) != 0)
    {
        {
            workm.t[0] = (LONG)pEff->Hot_x + (LONG)pEff->Mov_x;
            workm.t[1] = (LONG)pEff->Hot_y + (LONG)pEff->Mov_y;
            workm.t[2] = (LONG)pEff->Hot_z + (LONG)pEff->Mov_z;
            RotMatrix((SVECTOR*)&pEff->Cdir_x, &workm);
            CompM((MATRIX*)pEff->m, &workm, &workm2);
            CompM(&GsWSMATRIX, &workm2, &m);
            gte_SetRotTransMatrix(&m);
            if (StatFlag(STAT_MIRROR_MATRIX))
            {
                if (pP + nSpr + nSpr >= pP_limit)
                {
                    pEff->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                espDrawSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
                Vec.vx = (LONG)pEff->Pos_x;
                Vec.vy = (LONG)pEff->Pos_y;
                Vec.vz = (LONG)pEff->Pos_z;
                if (checkMirrorCutPlane((G.gCurrentRoom)->pRcut + G.SaveData.gCutNo, G.Mirror_flg, (VECTOR*)&Vec) != 0)
                {
                    CompM(&GsMWSMATRIX, &workm2, &m);
                    gte_SetRotTransMatrix(&m);
                    espDrawSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                    pP += nSpr;
                }
            }
            else
            {
                if (pP + nSpr >= pP_limit)
                {
                    pEff->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                espDrawSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
            }
            Flg = 1;
        }
    }
    else
    {
        if (Flg != 0)
        {
            gte_SetRotTransMatrix((MATRIX*)&GsWSMATRIX);
            Flg = 0;
        }
        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            if (pP + nSpr + nSpr >= pP_limit)
            {
                pEff->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            drawEspEffectSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
            pP += nSpr;
            Vec.vx = (LONG)pEff->Pos_x;
            Vec.vy = (LONG)pEff->Pos_y;
            Vec.vz = (LONG)pEff->Pos_z;
            if (checkMirrorCutPlane((G.gCurrentRoom)->pRcut + G.SaveData.gCutNo, G.Mirror_flg, (VECTOR*)&Vec) != 0)
            {
                gte_SetRotTransMatrix((MATRIX*)&GsMWSMATRIX);
                drawEspEffectSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
                Flg = 1;
            }
        }
        else
        {
            if (pP + nSpr >= pP_limit)
            {
                pEff->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            drawEspEffectSprites(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
            pP += nSpr;
        }
    }

loop_check:
    if (pEff != Esp)
    {
        goto loop_start;
    }
    pP_limit = (POLY_FT4*)((ULONG)pP + 0x100UL);
    pP_limit = (POLY_FT4*)((ULONG)pP_limit ^ g_addr);
    Trans.pPoly_ft4_keep = (POLY_FT4*)(((ULONG)pP_limit ^ g_addr) - 0x100UL);
}
