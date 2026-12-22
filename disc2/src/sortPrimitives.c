/* identical to func_80077924 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern ULONG* D_800D4CD8[64];
#define pEspdt D_800D4CD8
extern ULONG* D_800D4E18[64];
#define pEspmv D_800D4E18
extern ESP_WORK gEspWorkArray[96];
#define Esp gEspWorkArray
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
    SHORT Cut_no;
} SAVE_DATA_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x44];
    ULONG Ot1[2][1024];
    UCHAR pad1[0x213C - 0x2044];
    ROOM_WORK* pRoom;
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
extern TRANS gPolyFt4Pool;
#define Trans gPolyFt4Pool
extern GLOBAL gGpuWork;
#define G gGpuWork
extern MATRIX gCameraMatrix;
#define GsWSMATRIX gCameraMatrix
extern MATRIX gMirrorCameraMatrix;
#define GsMWSMATRIX gMirrorCameraMatrix
#define FOCAL_PIXELS(view_r) ((view_r) >> 7)
#define StatFlag(mask) (G.Status_flg & (mask))
#define STAT_MIRROR_MATRIX (1UL << 16)
#define gte_SetRotTransMatrix(m) { gte_SetRotMatrix(m); gte_SetTransMatrix(m); }
ULONG CheckPointInVcutArea(VECTOR* p, VCUT* cp);
ULONG CheckMirrorVisible(RCUT* pV0, UCHAR flg, VECTOR* pos);
VOID EspDrawRotatedSprites(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);
VOID EspDrawBillboardSprites(POLY_FT4* pP, ESP_WORK* pEff, ULONG Def_size, ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset);
VOID ComposeMatrix(MATRIX* m0, MATRIX* m1, MATRIX* m2);
MATRIX* RotMatrix(SVECTOR* v, MATRIX* m);
VOID GteSetRotMatrixWrapper(MATRIX* m);
VOID GteSetTransMatrixWrapper(MATRIX* m);
/**
 * Draws active ESP sprite effects for the current camera cut, projecting billboard or rotated 3D sprites
 * into the ordering table (including a mirror pass when enabled) and advancing the frame primitive buffer.
 */
VOID sortPrimitives(VOID)
{
    register POLY_FT4* poly;       // next free quad in this frame's buffer
    register POLY_FT4* polyLimit;  // end of this frame's buffer; reused to rebuild the keep pointer
    register ESP_WORK* esp;        // effect being drawn, walked down from Esp[96]
    register SSEQUENCE* seq;       // current animation frame of the effect
    VCUT* vcut;                    // current camera cut, for the visibility test
    register ULONG spriteCount;    // sprite count of the frame
    ULONG* ot;                     // ordering table of the current draw buffer
    LONG projection;               // projection distance from the cut's ViewR
    register ULONG work0;          // scratch: buffer index, effect X, then packet code (0x2E semi-trans, 0x2C opaque)
    register ULONG work1;          // scratch: effect Y, then default sprite size (Twh)
    register ULONG work2;          // scratch: effect Z, then sprite geometry offset (pGp)
    register ULONG flags;          // copy of the effect's Be_flg
    ULONG gteAltMatrix;            // nonzero while the GTE holds an effect or mirror matrix instead of GsWSMATRIX; read before first set
    MATRIX worldMatrix;            // effect matrix composed with the world matrix
    MATRIX localMatrix;            // effect position, then its rotation matrix
    MATRIX modelMatrix;            // effect local matrix
    VECTOR mirrorPos;              // effect position for the mirror visibility test
    ULONG cbufIdEncoded;           // XOR-encoded address of G.Cbuf_id
    ULONG primOffset;              // byte offset of this frame's buffer in Trans.Prim_poly_ft4
    ULONG viewR;                   // ViewR of the current cut
    ULONG otOffset;                // byte offset of this frame's ordering table in G
    ULONG globalBase;              // address of G
    ULONG wsMatrixEncoded;         // XOR-encoded address of GsWSMATRIX

    poly = Trans.pPoly_ft4_keep;

    cbufIdEncoded = ((ULONG)&G.Cbuf_id + 0x20000UL) ^ (ULONG)&Esp[96];
    work0 = *(UCHAR*)((cbufIdEncoded ^ (ULONG)&Esp[96]) - 0x20000UL);
    primOffset = work0 << 4;
    primOffset -= work0;
    primOffset <<= 10;
    polyLimit = (POLY_FT4*)((ULONG)&Trans.Prim_poly_ft4[0][384] + primOffset);

    viewR = (G.pRoom)->Cut[G.SaveData.Cut_no].ViewR;
    projection = FOCAL_PIXELS(viewR);

    vcut = G.Cccut;
    otOffset = work0 * sizeof(G.Ot1[0]);
    otOffset += (ULONG)&((GLOBAL*)0)->Ot1;
    globalBase = (ULONG)&G;
    ot = (ULONG*)(globalBase + otOffset);

    esp = &Esp[96];

    GteSetRotMatrixWrapper(&GsWSMATRIX);
    wsMatrixEncoded = ((ULONG)&GsWSMATRIX + 0x10000UL) ^ (ULONG)esp;
    GteSetTransMatrixWrapper((MATRIX*)((wsMatrixEncoded ^ (ULONG)esp) - 0x10000UL));

loop_start:
    esp--;
    work0 = esp->Pos_x;
    work1 = esp->Pos_y;
    work2 = esp->Pos_z;
    localMatrix.t[0] = work0;
    localMatrix.t[1] = work1;
    do
    {
        localMatrix.t[2] = work2;
        flags = esp->Be_flg;
        seq = esp->pAnmseq + esp->Anm_cnt;
        spriteCount = (ULONG)seq->nSpr;
        if ((flags & ESP_BE_DRAW) != ESP_BE_DRAW)
        {
            goto loop_check;
        }
    } while (0);
    if (CheckPointInVcutArea((VECTOR*)localMatrix.t, vcut) == 0 || spriteCount == 0)
    {
        goto loop_check;
    }

    if ((flags & ESP_BE_SEMI) != 0)
    {
        work0 = 0x2E;
    }
    else
    {
        work0 = 0x2C;
    }
    work1 = (ULONG)seq->Twh;
    work2 = (ULONG)seq->pGp;
    if ((flags & ESP_BE_ROT3D) != 0)
    {
        {
            localMatrix.t[0] = (LONG)esp->Hot_x + (LONG)esp->Mov_x;
            localMatrix.t[1] = (LONG)esp->Hot_y + (LONG)esp->Mov_y;
            localMatrix.t[2] = (LONG)esp->Hot_z + (LONG)esp->Mov_z;
            RotMatrix((SVECTOR*)&esp->Cdir_x, &localMatrix);
            ComposeMatrix((MATRIX*)esp->m, &localMatrix, &modelMatrix);
            ComposeMatrix(&GsWSMATRIX, &modelMatrix, &worldMatrix);
            gte_SetRotTransMatrix(&worldMatrix);
            if (StatFlag(STAT_MIRROR_MATRIX))
            {
                if (poly + spriteCount + spriteCount >= polyLimit)
                {
                    esp->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                EspDrawRotatedSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
                poly += spriteCount;
                mirrorPos.vx = (LONG)esp->Pos_x;
                mirrorPos.vy = (LONG)esp->Pos_y;
                mirrorPos.vz = (LONG)esp->Pos_z;
                if (CheckMirrorVisible((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&mirrorPos) != 0)
                {
                    ComposeMatrix(&GsMWSMATRIX, &modelMatrix, &worldMatrix);
                    gte_SetRotTransMatrix(&worldMatrix);
                    EspDrawRotatedSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
                    poly += spriteCount;
                }
            }
            else
            {
                if (poly + spriteCount >= polyLimit)
                {
                    esp->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                EspDrawRotatedSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
                poly += spriteCount;
            }
            gteAltMatrix = 1;
        }
    }
    else
    {
        if (gteAltMatrix != 0)
        {
            gte_SetRotTransMatrix((MATRIX*)&GsWSMATRIX);
            gteAltMatrix = 0;
        }
        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            if (poly + spriteCount + spriteCount >= polyLimit)
            {
                esp->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            EspDrawBillboardSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
            poly += spriteCount;
            mirrorPos.vx = (LONG)esp->Pos_x;
            mirrorPos.vy = (LONG)esp->Pos_y;
            mirrorPos.vz = (LONG)esp->Pos_z;
            if (CheckMirrorVisible((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&mirrorPos) != 0)
            {
                gte_SetRotTransMatrix((MATRIX*)&GsMWSMATRIX);
                EspDrawBillboardSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
                poly += spriteCount;
                gteAltMatrix = 1;
            }
        }
        else
        {
            if (poly + spriteCount >= polyLimit)
            {
                esp->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            EspDrawBillboardSprites(poly, esp, work1, spriteCount, projection, ot, work0, work2);
            poly += spriteCount;
        }
    }

loop_check:
    if (esp != Esp)
    {
        goto loop_start;
    }
    polyLimit = (POLY_FT4*)((ULONG)poly + 0x100UL);
    polyLimit = (POLY_FT4*)((ULONG)polyLimit ^ globalBase);
    Trans.pPoly_ft4_keep = (POLY_FT4*)(((ULONG)polyLimit ^ globalBase) - 0x100UL);
}
