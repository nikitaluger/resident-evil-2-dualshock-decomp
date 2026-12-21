/* adapted from similar verified C in func_800408C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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
typedef struct { SHORT x, y, w, h; } RECT;
typedef struct TIM_IMAGE
{
    LONG mode;
    RECT* crect;
    ULONG* caddr;
    RECT* prect;
    ULONG* paddr;
} TIM_IMAGE;
typedef struct PARTS_W
{
    ULONG Be_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    UCHAR Parts_no;
    SCHAR Timer1;
    CHAR Timer2;
    UCHAR Sabun_flg;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
    SHORT Sabun_cnt0;
    SHORT Timer0;
    SHORT Timer3;
    ULONG* pSa_dat_head;
    SHORT Size_x;
    SHORT Size_y;
    SHORT Size_z;
    SHORT dummy03;
    ULONG* pOya_parts;
    SHORT Free[10];
} PARTS_W;
typedef struct MODEL_WORK { ULONG Attribute; } MODEL_WORK;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR pad0[0x104 - 0xC];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    UCHAR pad1[0x180 - 0x110];
    ULONG* pSub0_kan_t_ptr;
    ULONG* pSub0_seq_t_ptr;
    UCHAR pad2[0x198 - 0x188];
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x2134];
    ULONG* pPl_emd_top;
    ULONG* pPl_pac_top;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern USHORT gPlwFileNoTable[16];
#define Plw_no gPlwFileNoTable
extern MATRIX gIdentityMatrix;
#define GsIDMATRIX gIdentityMatrix
extern VOID (*gPlWeaponInitTable[])(ENEMY_WORK*);
#define Pl_weapon_init gPlWeaponInitTable
static const CHAR WepDataStr[16] = "WEP DATA\0\0\0\0\0\0\0";
#define CD_READ_VSYNC 0
#define PLD_08 0x08
#define PLD_0A 0x0A
#define PLD_0F 0x0F
#define ITEM_00 0
#define ITEM_02 2
#define PL08W02_PLW 523
#define PlWeapon(pPl) ((pPl)->Type & 0xFFF)
ULONG cdReadSectors(ULONG fno, ULONG* buf, ULONG mode, UCHAR* name);
VOID loadSelectSpritePrimitive(ULONG* pTim);
TIM_IMAGE* getSelectSpritePrimitive(TIM_IMAGE* pTim);
LONG setupGpuPrimitive(RECT* pRect, ULONG* paddr);
VOID prepareSpritePrimitive(LONG mode);
VOID setTmdTexture(LONG mode, ULONG* pTmd, LONG tpage, LONG clut);
ULONG buildGt3Packets(MODEL_WORK* pMw, ULONG* pPacket, ULONG flg);
ULONG buildGt4Packets(MODEL_WORK* pMw, ULONG* pPacket, ULONG flg);
/**
 * Loads the player's weapon model from CD, uploads its TIM texture, initializes weapon part work
 * entries, attaches the first weapon part to body part 11, and then calls the weapon-specific init
 * callback.
 */
VOID loadPlayerWeaponModel(ENEMY_WORK* pEm)
{
    register PARTS_W* pWeaponPart;     /* weapon part being set up */
    PARTS_W* pFirstWeaponPart;         /* first weapon part */
    register ULONG loadAddr;           /* CD read destination, same as emdTop */
    register ULONG packetPtr;          /* write position in the packet pool */
    register ULONG* pHeader;           /* weapon model header: offsets of seq, kan, TMD and TIM */
    TIM_IMAGE timImage;
    register TIM_IMAGE* pTim;
    register ULONG* pTmdEntry;         /* TMD object entry of the part (14 words per part) */
    register ULONG emdTop;             /* load address of the weapon model */
    register ULONG weaponPartsCount;   /* weapon part count, half the TMD object count */
    register ULONG nextPartsNo;        /* Parts_no of the next new part */
    register PARTS_W* pBodyPart;       /* body part 11 */
    register ULONG fileNoOffset;       /* Id 15: 0 or 1 added to Plw_no[15] */

    pWeaponPart = (PARTS_W*)G.pPl_emd_top;

    pFirstWeaponPart = pWeaponPart;
    emdTop = (ULONG)(pWeaponPart + 20);

    loadAddr = emdTop;
    if (pEm->Id != PLD_0F)
    {
        cdReadSectors(Plw_no[pEm->Id] + PlWeapon(pEm), (ULONG*)loadAddr, CD_READ_VSYNC, (UCHAR*)WepDataStr);
    }
    else
    {
        fileNoOffset = PlWeapon(pEm) != ITEM_00;

        cdReadSectors(Plw_no[pEm->Id] + fileNoOffset, (ULONG*)emdTop, CD_READ_VSYNC, (UCHAR*)WepDataStr);
    }

    pHeader = (ULONG*)(loadAddr + *(ULONG*)loadAddr);

    weaponPartsCount = *(ULONG*)(emdTop + pHeader[2] + 8) >> 1;
    nextPartsNo = pEm->Parts_num;
    pEm->Parts_num += weaponPartsCount;

    pEm->pSub0_seq_t_ptr = (ULONG*)(emdTop + pHeader[0]);
    pEm->pSub0_kan_t_ptr = (ULONG*)(emdTop + pHeader[1]);

    loadSelectSpritePrimitive((ULONG*)(emdTop + pHeader[3]));
    pTim = getSelectSpritePrimitive(&timImage);

    pTim->prect->x = (pEm->Tpage << 6) - 924;
    pTim->prect->y = 480;
    pTim->prect->w = 28;
    pTim->prect->h = 32;

    setupGpuPrimitive(pTim->prect, pTim->paddr);
    prepareSpritePrimitive(0);

    pTim->crect->x = 240;
    pTim->crect->y = pEm->Clut + 481;
    pTim->crect->w = 16;

    setupGpuPrimitive(pTim->crect, pTim->caddr);
    prepareSpritePrimitive(0);

    setTmdTexture(2, (ULONG*)(emdTop + pHeader[2]), pEm->Tpage, pEm->Clut);

    pTmdEntry = (ULONG*)(emdTop + pHeader[2]) + 3;
    packetPtr = (ULONG)G.pPl_pac_top;

    do
    {
        pWeaponPart->pSuper = (ULONG*)&GsIDMATRIX;
        pWeaponPart->pOya_parts = 0;
        pWeaponPart->Pos_x = pWeaponPart->Old_x = 0;
        pWeaponPart->Pos_y = pWeaponPart->Old_y = 0;
        pWeaponPart->Pos_z = pWeaponPart->Old_z = 0;
        pWeaponPart->pTmd = pTmdEntry;
        pWeaponPart->pTmd2 = pTmdEntry + 7;
        *(LONG*)&pWeaponPart->Workm.m[0][0] = ONE;
        *(LONG*)&pWeaponPart->Workm.m[0][2] = 0;
        *(LONG*)&pWeaponPart->Workm.m[1][1] = ONE;
        *(LONG*)&pWeaponPart->Workm.m[2][0] = 0;
        *(LONG*)&pWeaponPart->Workm.m[2][2] = ONE;
        pWeaponPart->Workm.t[0] = 0;
        pWeaponPart->Workm.t[1] = 0;
        pWeaponPart->Workm.t[2] = 0;
        *(LONG*)&pWeaponPart->M[0][0] = ONE;
        *(LONG*)&pWeaponPart->M[0][2] = 0;
        *(LONG*)&pWeaponPart->M[1][1] = ONE;
        *(LONG*)&pWeaponPart->M[2][0] = 0;
        *(LONG*)&pWeaponPart->M[2][2] = ONE;

        pWeaponPart->Attribute = 0;
        pWeaponPart->Poly_rgb = 0x808080;
        *(LONG*)&pWeaponPart->Cdir_x = 0;
        pWeaponPart->Cdir_z = 0;
        pWeaponPart->Be_flg = 0;
        *(SHORT*)&pWeaponPart->Workm.t[0] = 0;
        pWeaponPart->Parts_no = nextPartsNo;

        pWeaponPart->pPacket = (ULONG*)packetPtr;
        packetPtr = buildGt3Packets((MODEL_WORK*)&pWeaponPart->Attribute, (ULONG*)packetPtr, 1);

        pWeaponPart->pPacket2 = (ULONG*)packetPtr;
        packetPtr = buildGt4Packets((MODEL_WORK*)&pWeaponPart->Attribute, (ULONG*)packetPtr, 1);

        nextPartsNo++;
        pWeaponPart++;
        pTmdEntry += 14;
    } while (--weaponPartsCount);

    pWeaponPart = pFirstWeaponPart;
    pBodyPart = pEm->pSin_parts_ptr + 11;
    pBodyPart->pTmd = pWeaponPart->pTmd;
    pBodyPart->pTmd2 = pWeaponPart->pTmd2;
    pBodyPart->pPacket = pWeaponPart->pPacket;
    pBodyPart->pPacket2 = pWeaponPart->pPacket2;

    Pl_weapon_init[PlWeapon(pEm)](pEm);
}
