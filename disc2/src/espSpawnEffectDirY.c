/* identical to espSpawnEffectDirY in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern ULONG* gResDataPtr[64];
#define pEspdt gResDataPtr
extern ULONG* gResSubPtr[64];
#define pEspmv gResSubPtr
extern ESP_WORK gEspWorkArray[96];
#define Esp gEspWorkArray
#define EspData(pData) ((ESP_DATA_HDR*)(pData))
#define EspWork(m) (*(ULONG*)&(m))
#define EspCopy(e) do { ((ULONG*)(e))[0] = ((ULONG*)(e)->pMoveseq)[0]; ((ULONG*)(e))[1] = ((ULONG*)(e)->pMoveseq)[1]; ((ULONG*)(e))[2] = ((ULONG*)(e)->pMoveseq)[2]; ((ULONG*)(e))[3] = ((ULONG*)(e)->pMoveseq)[3]; ((ULONG*)(e))[4] = ((ULONG*)(e)->pMoveseq)[4]; ((ULONG*)(e))[5] = ((ULONG*)(e)->pMoveseq)[5]; } while (0)
/**
 * Spawns an ESP effect of the given id/type at the requested direction: finds free work slots,
 * initializes the root effect from its data and move tables, then creates one child effect per
 * remaining move group. Returns the root slot index, 0xFF when no slot is free, or 0xFE when a child
 * could not be allocated.
 */
UCHAR espSpawnEffectDirY(ULONG effectKey, LONG dir_y, MATRIX* pMatrix, SVECTOR* pHot, SVECTOR* pDirVec)
{
    ULONG id = effectKey >> ESP_ID_SHIFT;               // effect id
    ULONG tp = (UCHAR)(effectKey >> ESP_TYPE_SHIFT);    // type byte
    ULONG* pData;                                 // effect data block
    ULONG* pMove;                                 // move table of the type, then its first group
    ULONG nseq;                                   // number of move groups (one slot each)
    ULONG sprg_ofs;                               // sprite group list offset from pData, in halfwords
    ESP_WORK* pEsp;                               // slot being filled
    ULONG* pGrp;                                  // move group of the child
    LONG slot;                                    // parent slot index
    LONG n;                                       // free-slot search index
    ULONG j;                                      // group skip counter
    ESP_BODY_W* pSrc;                             // parent body (Be_flg on)
    UCHAR* pBody0;                                // &Esp[0].Be_flg

    pData = pEspdt[id];
    pMove = pEspmv[id];
    pMove = (ULONG*)((UCHAR*)pMove + 4 * (*(USHORT*)((UCHAR*)pMove + 2 * (tp & ESP_TYPE_MOVE))));
    nseq = *pMove & 0xFFFF;
    pMove = pMove + 1;                      // skip the group count word
    sprg_ofs = (*pData & 0xFFFF) * 4 + 4;

    // first free slot, searching down from the top
    n = 96;
    while (n != 0)
    {
        n--;
        if (Esp[n].Be_flg == ESP_BE_FREE)
        {
            goto found;
        }
    }
    return 0xFF;
found:
    slot = n;
    pEsp = &Esp[slot];
    pEsp->Be_flg = ESP_BE_SPAWN;
    pEsp->Wk_no = ESP_WK_ROOT;
    pEsp->Padd0 = 0;
    EspWork(pEsp->Id) = (tp << 16) + id;    // Id, Id2 = 0, Type, Mov_cnt = 0
    *(USHORT*)&pEsp->Anm_time = EspData(pData)->Anmseq[0].Time;
    pEsp->DirY = dir_y;
    EspWork(pEsp->Mov_x) = 0;
    EspWork(pEsp->Mov_z) = (ULONG)EspData(pData)->Tpage << 16;
    if (pHot != NULL)
    {
        EspWork(pEsp->Hot_x) = ((ULONG*)pHot)[0];
        EspWork(pEsp->Hot_z) = ((ULONG*)pHot)[1];
    }
    else
    {
        EspWork(pEsp->Hot_x) = 0;
        EspWork(pEsp->Hot_z) = 0;
    }
    pEsp->Clut = (USHORT)(EspData(pData)->Clut + (tp >> ESP_TYPE_CLUT_SHIFT) * 0x40);
    EspWork(pEsp->Pos_x) = 0;
    EspWork(pEsp->Pos_z) = effectKey << 16;    // Pos_z = 0, Mag = low half of bit
    EspWork(pEsp->Old_x) = 0;
    EspWork(pEsp->Old_z) = 0x10000;      // Old_z = 0, Padd1 = 1
    EspWork(pEsp->Cdir_x) = 0;
    EspWork(pEsp->Cdir_z) = 0;           // Cdir_z = 0, Padd2 = 0
    *(MATRIX*)pEsp->m = *pMatrix;
    pEsp->pMat = pMatrix;
    pEsp->pAnmseq = (SSEQUENCE*)EspData(pData)->Anmseq;
    pEsp->pSprg = (SPRITEGp*)((UCHAR*)pData + sprg_ofs * 2);
    pEsp->pMoveseq = (MSEQUENCE*)(pMove + 1);
    EspCopy(pEsp);
    EspWork(pEsp->Cdir_x) = *(ULONG*)pDirVec;
    pEsp->Cdir_z = ((USHORT*)pDirVec)[2];

    // one child per remaining move group, searched below the parent's slot (0xFE when none is free);
    // the Be_flg/Padd0 stores precede the body copy that overwrites them
    while (--nseq != 0)
    {
        pBody0 = (UCHAR*)&Esp[0].Be_flg;
        pSrc = (ESP_BODY_W*)(pBody0 + slot * sizeof(ESP_WORK));
        while (n != 0)
        {
            n--;
            if (Esp[n].Be_flg == ESP_BE_FREE)
            {
                goto found_child;
            }
        }
        return 0xFE;
found_child:
        pEsp = &Esp[n];
        pEsp->Be_flg = ESP_BE_SPAWN;
        pEsp->Padd0 = 0;
        *(ESP_BODY_W*)&pEsp->Be_flg = *pSrc;
        pEsp->Wk_no = (UCHAR)slot;
        pGrp = pMove;
        j = nseq;
        do
        {
            j--;
            pGrp += (*pGrp & 0xFFFF) * 6 + 1;
        } while (j != 0);
        pGrp++;
        pEsp->pMoveseq = (MSEQUENCE*)pGrp;
        EspCopy(pEsp);
        EspWork(pEsp->Cdir_x) = *(ULONG*)pDirVec;
        pEsp->Cdir_z = ((USHORT*)pDirVec)[2];
    }
    return (UCHAR)slot;
}
