#define Pl_weapon_init Pl_weapon_init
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
extern GLOBAL gGame;
#define G gGame
extern USHORT Plw_no[16];
extern MATRIX gIdentityMatrix;
extern VOID (*Pl_weapon_init[])(ENEMY_WORK*);
static const CHAR WepDataStr[16] = "WEP DATA\0\0\0\0\0\0\0";
#define CD_READ_VSYNC 0
#define PLD_08 0x08
#define PLD_0A 0x0A
#define PLD_0F 0x0F
#define ITEM_00 0
#define ITEM_02 2
#define PL08W02_PLW 523
#define PlWeapon(pPl) ((pPl)->Type & 0xFFF)
ULONG CdRead(ULONG fno, ULONG* buf, ULONG mode, UCHAR* name);
VOID OpenTIM(ULONG* pTim);
TIM_IMAGE* ReadTIM(TIM_IMAGE* pTim);
LONG LoadImage(RECT* pRect, ULONG* paddr);
VOID DrawSync(LONG mode);
VOID Mapping_tmd(LONG mode, ULONG* pTmd, LONG tpage, LONG clut);
ULONG buildModelGt3Primitives(MODEL_WORK* pMw, ULONG* pPacket, ULONG flg);
ULONG PresetObjectGT4_neo(MODEL_WORK* pMw, ULONG* pPacket, ULONG flg);
/**
 * Loads the player weapon model for the current character/weapon and attaches it.
 * Reads the weapon PLW file, uploads its TIM texture/clut, initializes weapon parts
 * (matrices, packets, TMD pointers), links the first weapon part to body part 11,
 * then calls the weapon-specific init routine.
 */
VOID Pl_weapon_chg(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;     // weapon part being set up
    PARTS_W* pO_ptr;              // first weapon part
    register ULONG Mem;           // CdRead destination, same as Emd_top
    register ULONG Pac;           // write position in the packet pool
    register ULONG* Head;         // weapon model header: offsets of seq, kan, TMD and TIM
    TIM_IMAGE Tim_image;
    register TIM_IMAGE* pTim;
    register ULONG* pT_head;      // TMD object entry of the part (14 words per part)
    register ULONG Emd_top;       // load address of the weapon model
    register ULONG Wparts_num;    // weapon part count, half the TMD object count
    register ULONG Parts_no;      // Parts_no of the next new part
    register PARTS_W* pO;         // body part 11
    register ULONG No_ofs;        // Id 15: 0 or 1 added to Plw_no[15]

    pP_ptr = (PARTS_W*)G.pPl_emd_top;

    pO_ptr = pP_ptr;
    Emd_top = (ULONG)(pP_ptr + 20);

    Mem = Emd_top;
    if (pEm->Id != PLD_0F)
    {
#if 0
        CdRead(Plw_no[pEm->Id] + PlWeapon(pEm), (ULONG*)Mem, CD_READ_VSYNC, (UCHAR*)WepDataStr);
#else
        if ((pEm->Id == PLD_08 || pEm->Id == PLD_0A) && PlWeapon(pEm) == ITEM_02)
        {
            CdRead(PL08W02_PLW, (ULONG*)Emd_top, CD_READ_VSYNC, (UCHAR*)WepDataStr);
        }
        else
        {
            CdRead(Plw_no[pEm->Id] + PlWeapon(pEm), (ULONG*)Mem, CD_READ_VSYNC, (UCHAR*)WepDataStr);
        }
#endif
    }
    else
    {
        No_ofs = PlWeapon(pEm) != ITEM_00;

        CdRead(Plw_no[pEm->Id] + No_ofs, (ULONG*)Emd_top, CD_READ_VSYNC, (UCHAR*)WepDataStr);
    }

    Head = (ULONG*)(Mem + *(ULONG*)Mem);

    Wparts_num = *(ULONG*)(Emd_top + Head[2] + 8) >> 1;
    Parts_no = pEm->Parts_num;
    pEm->Parts_num += Wparts_num;

    pEm->pSub0_seq_t_ptr = (ULONG*)(Emd_top + Head[0]);
    pEm->pSub0_kan_t_ptr = (ULONG*)(Emd_top + Head[1]);

    OpenTIM((ULONG*)(Emd_top + Head[3]));
    pTim = ReadTIM(&Tim_image);

    pTim->prect->x = (pEm->Tpage << 6) - 924;
    pTim->prect->y = 480;
    pTim->prect->w = 28;
    pTim->prect->h = 32;

    LoadImage(pTim->prect, pTim->paddr);
    DrawSync(0);

    pTim->crect->x = 240;
    pTim->crect->y = pEm->Clut + 481;
    pTim->crect->w = 16;

    LoadImage(pTim->crect, pTim->caddr);
    DrawSync(0);

    Mapping_tmd(2, (ULONG*)(Emd_top + Head[2]), pEm->Tpage, pEm->Clut);

    pT_head = (ULONG*)(Emd_top + Head[2]) + 3;
    Pac = (ULONG)G.pPl_pac_top;

    do
    {
        pP_ptr->pSuper = (ULONG*)&gIdentityMatrix;
        pP_ptr->pOya_parts = 0;
        pP_ptr->Pos_x = pP_ptr->Old_x = 0;
        pP_ptr->Pos_y = pP_ptr->Old_y = 0;
        pP_ptr->Pos_z = pP_ptr->Old_z = 0;
        pP_ptr->pTmd = pT_head;
        pP_ptr->pTmd2 = pT_head + 7;
        *(LONG*)&pP_ptr->Workm.m[0][0] = ONE;
        *(LONG*)&pP_ptr->Workm.m[0][2] = 0;
        *(LONG*)&pP_ptr->Workm.m[1][1] = ONE;
        *(LONG*)&pP_ptr->Workm.m[2][0] = 0;
        *(LONG*)&pP_ptr->Workm.m[2][2] = ONE;
        pP_ptr->Workm.t[0] = 0;
        pP_ptr->Workm.t[1] = 0;
        pP_ptr->Workm.t[2] = 0;
        *(LONG*)&pP_ptr->M[0][0] = ONE;
        *(LONG*)&pP_ptr->M[0][2] = 0;
        *(LONG*)&pP_ptr->M[1][1] = ONE;
        *(LONG*)&pP_ptr->M[2][0] = 0;
        *(LONG*)&pP_ptr->M[2][2] = ONE;

        pP_ptr->Attribute = 0;
        pP_ptr->Poly_rgb = 0x808080;
        *(LONG*)&pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_z = 0;
        pP_ptr->Be_flg = 0;
        *(SHORT*)&pP_ptr->Workm.t[0] = 0;
        pP_ptr->Parts_no = Parts_no;

        pP_ptr->pPacket = (ULONG*)Pac;
        Pac = buildModelGt3Primitives((MODEL_WORK*)&pP_ptr->Attribute, (ULONG*)Pac, 1);

        pP_ptr->pPacket2 = (ULONG*)Pac;
        Pac = PresetObjectGT4_neo((MODEL_WORK*)&pP_ptr->Attribute, (ULONG*)Pac, 1);

        Parts_no++;
        pP_ptr++;
        pT_head += 14;
    } while (--Wparts_num);

    pP_ptr = pO_ptr;
    pO = pEm->pSin_parts_ptr + 11;
    pO->pTmd = pP_ptr->pTmd;
    pO->pTmd2 = pP_ptr->pTmd2;
    pO->pPacket = pP_ptr->pPacket;
    pO->pPacket2 = pP_ptr->pPacket2;

    Pl_weapon_init[PlWeapon(pEm)](pEm);
}
