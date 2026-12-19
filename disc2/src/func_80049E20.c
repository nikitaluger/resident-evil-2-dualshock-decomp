/* identical to func_80049E48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct VCUT { UCHAR pad[0x40]; } VCUT;
typedef struct LIGHT_CUT_DATA { UCHAR pad[0x40]; } LIGHT_CUT_DATA;
typedef struct RCUT
{
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;
typedef struct MODEL_LINK_INFO
{
    ULONG* Tim_adr;
    ULONG* Tmd_adr;
} MODEL_LINK_INFO;
typedef struct ROOM_WORK
{
    UCHAR nSprite;
    UCHAR nCut;
    UCHAR nOmodel;
    UCHAR nItem;
    UCHAR nDoor;
    UCHAR nRoom_at;
    UCHAR Reverb_lv;
    UCHAR nSprite_max;
    ULONG* pEdt0;
    ULONG* pVh0;
    ULONG* pVb0;
    ULONG padd0;
    ULONG padd1;
    ULONG* pRbj_end;
    ULONG* pSca;
    RCUT* pRcut;
    VCUT* pVcut;
    LIGHT_CUT_DATA* pLight;
    MODEL_LINK_INFO* pOmodel;
    SHORT* pFloor;
    SHORT* pBlock;
    UCHAR* pMessage;
    UCHAR* pMessage_sub;
    ULONG* pScrl;
    SHORT* pScdx;
    SHORT* pScd;
    ULONG* pEsp_hed;
    ULONG* pEsp_end;
    ULONG* pEsp_tim;
    ULONG* pEsp_tim_end;
    ULONG* pRbj;
    RCUT Cut[1];
} ROOM_WORK;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
} ENEMY_WORK;
typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR pad0[0x154 - 0x9];
    USHORT Status_flg;
    SHORT Life;
    UCHAR pad1[0x162 - 0x158];
    SHORT Max_life;
    UCHAR pad2[0x1E4 - 0x164];
    struct OBJ_MODEL_WORK* pOn_om;
    UCHAR pad3[0x218 - 0x1E8];
    USHORT Poison_timer;
    UCHAR Poison_down;
    UCHAR pad4[0x21C - 0x21B];
} PLAYER_WORK;
typedef struct EM_BIN_INFO
{
    USHORT Id;
    USHORT Use;
} EM_BIN_INFO;
typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;
    UCHAR pad[0x1F8 - 4];
} OBJ_MODEL_WORK;
typedef struct SAVE_DATA
{
    UCHAR pad0[0xCB];
    UCHAR Pl_poison_down;
    USHORT Pl_poison_timer;
    UCHAR pad1[0xD6 - 0xCE];
    SHORT Pl_life;
    UCHAR pad2[0x234 - 0xD8];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT Cut_no;
    UCHAR pad3[0x244 - 0x23A];
    SHORT Change_player;
    UCHAR pad4[0x444 - 0x246];
    ULONG Zapping_flg[2];
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x213C];
    ROOM_WORK* pRoom;
    UCHAR* pFree_work_head;
    UCHAR* pFree_work;
    ENEMY_WORK* pEm;
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad1[0x3988 - 0x2150];
    ULONG Rbj_set_flg;
    UCHAR pad2[0x399D - 0x398C];
    UCHAR Font_stage_no;
    UCHAR pad3[0x39F0 - 0x399E];
    ULONG Status_flg;
    UCHAR pad4[0x3A08 - 0x39F4];
    UCHAR Ctpage;
    UCHAR Cclut;
    UCHAR Next_cut_no;
    UCHAR Enemy_num;
    UCHAR pad5[0x3A10 - 0x3A0C];
    PLAYER_WORK Player;
    ENEMY_WORK* pEnemy[34];
    UCHAR pad6[0x4134 - 0x3CB4];
    EM_BIN_INFO Em_bin_info[2];
    OBJ_MODEL_WORK Ob_model[32];
    OBJ_MODEL_WORK* pObj_work_end;
    UCHAR pad7[0x8064 - 0x8040];
    ULONG Em_default;
    UCHAR pad8[0x82B8 - 0x8068];
    UCHAR Font_type;
    UCHAR pad9[0x8400 - 0x82B9];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL D_800CC1A0;
#define G D_800CC1A0
extern UCHAR D_800D5BC3;
extern UCHAR D_800DFA8F;
extern SHORT* D_800A71CC[7];
#define Room_set_task_wait D_800DFA8F
#define RoomFile(stage, room) (D_800A71CC[(stage)][(room)])
#define CTPAGE(g) (*(USHORT*)&(g).Ctpage)
#define CLUT_PAGE(tpage, clut) ((tpage) | ((clut) << 8))
#define SetTexturePage(tpage, clut) (CTPAGE(G) = CLUT_PAGE(tpage, clut))
#define FONT_TIM_BUF ((ULONG*)0x801BFA14)
#define ST1_FONT_TIM 213
#define RDT_ALT_OFS 0x7D
#define CD_READ_TASK 1
#define CORE_VB_STREAM_ROOM 1
#define PLD_0B 0x0B
#define EM_R0_INIT 0
#define PL_R0_INIT 0
#define STAT_MASK_KEEP 0xFFF04000UL
#define STATUS_FLG_BIT9 0x200U
#define STATUS_FLG_BIT10 0x400U
#define ZAPPING_EVENT_5 5
#define ZAPPING_EVENT_6 6
#define ZAPPING_EVENT_15 15
VOID func_8005A41C(VOID);
ULONG func_80077318(ULONG* p, ULONG x);
VOID func_80068F9C(ULONG pl_id);
VOID func_8003BB0C(ENEMY_WORK* pEm);
VOID func_800599D8(UCHAR a, UCHAR b);
VOID func_80031FB0(ULONG n);
ULONG func_80012FB8(ULONG fno, ULONG* buf, ULONG mode, UCHAR* name);
VOID func_800769F8();
VOID func_80029C94(VOID);
VOID func_8002C7C8(ULONG Fc);
UCHAR func_8001BBA4(VOID);
VOID func_80059E2C(VOID);
VOID func_80052CEC(VOID);
VOID func_8005A860(VOID);
VOID func_8003BFC8(ENEMY_WORK* pEm);
VOID func_80053500(VOID);
VOID func_8005A074(VOID);
VOID func_80018E08(VOID);
VOID func_80049A74(VOID);
VOID func_8001AAA0(VOID);
VOID func_8004A66C(VOID);
VOID func_80049AA8(VOID);
VOID func_8006931C(VOID);
VOID func_80049E20(VOID)
{
    register GLOBAL* pG = &G;
    register ULONG i;
    register ULONG Size;        // bytes of the RDT read
    register ULONG* pRcut;      // cursor over the room header pointers
    register ENEMY_WORK* pEm;   // the player work, viewed as an enemy work
    register ENEMY_WORK** ppEm; // cursor over the enemy pointer table
    register UCHAR old_pl_id;   // player id before the change; selects whether life is restored

    pEm = (ENEMY_WORK*)&pG->Player;
    pG->Rbj_set_flg = 0;
    pG->Player.pOn_om = NULL;
    // keeps STAT_SAVEGAME_EX and bits 20-31
    pG->Status_flg &= STAT_MASK_KEEP;
    pG->Player.Status_flg &= ~((STATUS_FLG_BIT9 | STATUS_FLG_BIT10));
    pG->pFree_work = pG->pFree_work_head;
    pG->pRoom = (ROOM_WORK*)pG->pFree_work_head;
    func_8005A41C();
    pG->ppEnemy_end = &pG->pEnemy[2];
    pG->Enemy_num = 0;
    ppEm = &pG->pEnemy[1];
    i = 0x21;
    do
    {
        *ppEm++ = (ENEMY_WORK*)&pG->Em_default;
    } while (--i);
    pG->Em_bin_info[0].Use = 0;
    pG->Em_bin_info[1].Use = 0;
    pG->pObj_work_end = pG->Ob_model;
    // clears Ob_model[0] 32 times, not each element
    for (i = 0; i < 32; i++)
    {
        pG->Ob_model[0].Be_flg = 0;
    }

    if ((USHORT)pEm->Id != pG->SaveData.Change_player)
    {
        if (pG->SaveData.Change_player < 0xC)
        {
            if ((pG->SaveData.Change_player & 1U) != 0)
            {
                if (func_80077318(pG->SaveData.Zapping_flg, ZAPPING_EVENT_6) != 0)
                {
                    pG->SaveData.Change_player = 9;
                }
            }
            else
            {
                if (func_80077318(pG->SaveData.Zapping_flg, ZAPPING_EVENT_5) != 0)
                {
                    pG->SaveData.Change_player = 8;
                }
                if (func_80077318(pG->SaveData.Zapping_flg, ZAPPING_EVENT_15) != 0)
                {
                    pG->SaveData.Change_player = 10;
                }
            }
        }
        old_pl_id = pEm->Id;
        pEm->Id = (UCHAR)pG->SaveData.Change_player;
        func_80068F9C((INT)pG->SaveData.Change_player);
        func_8003BB0C(pEm);
        *(LONG*)&pEm->Routine_0 = EM_R0_INIT;
        if ((USHORT)pG->SaveData.Change_player >= 0xE && (USHORT)pG->SaveData.Change_player <= 0xF)
        {
            pG->SaveData.Pl_life = pG->Player.Life;
            pG->SaveData.Pl_poison_down = pG->Player.Poison_down;
            pG->SaveData.Pl_poison_timer = pG->Player.Poison_timer;
            pG->Player.Poison_down = 0;
            pG->Player.Poison_timer = 0;
            pG->Player.Life = pG->Player.Max_life;
        }
        else if (PLD_0B < old_pl_id)
        {
            pG->Player.Life = pG->SaveData.Pl_life;
            pG->Player.Poison_down = pG->SaveData.Pl_poison_down;
            pG->Player.Poison_timer = pG->SaveData.Pl_poison_timer;
        }
        D_800D5BC3 = 1;
        // cast passes the halfword unnarrowed, as an unprototyped call
        ((VOID (*)(LONG, LONG))func_800599D8)(pG->SaveData.Change_player, CORE_VB_STREAM_ROOM);
    }

    Room_set_task_wait = 0;
    func_80031FB0(1);

    if (pG->SaveData.Stage_no != (UINT)pG->Font_stage_no)
    {
        pG->Font_stage_no = (UCHAR)pG->SaveData.Stage_no;
        // reads Font_stage_no back, the byte-truncated stage
        func_80012FB8((ULONG)pG->Font_stage_no + ST1_FONT_TIM, FONT_TIM_BUF, CD_READ_TASK, (UCHAR*)"FONT TIM");
        SetTexturePage(29, 0);
        func_800769F8(FONT_TIM_BUF);
        func_80031FB0(1);
        func_80029C94();
    }

    SetTexturePage(5, 13);
    do
    {
        // keeps the store above ahead of the Font_type load
    } while (0);
    if (pG->Font_type != 0)
    {
        Size = func_80012FB8((ULONG)(USHORT)RoomFile(pG->SaveData.Stage_no, pG->SaveData.Room_no) + RDT_ALT_OFS, (ULONG*)pG->pRoom, CD_READ_TASK, (UCHAR*)"RDT");
    }
    else
    {
        Size = func_80012FB8((ULONG)(USHORT)RoomFile(pG->SaveData.Stage_no, pG->SaveData.Room_no), (ULONG*)pG->pRoom, CD_READ_TASK, (UCHAR*)"RDT");
    }

    // header offsets become addresses; null stays
    pRcut = &(pG->pRoom)->pEdt0;
    do
    {
        if (*pRcut != NULL)
        {
            *pRcut = (ULONG*)((INT)*pRcut + (INT)pG->pRoom);
        }
        pRcut++;
    } while (pRcut < (ULONG**)(pG->pRoom)->Cut);

    // each cut's pSp offset becomes an address
    for (i = 0; i < (pG->pRoom)->nCut; i++)
    {
        (pG->pRoom)->pRcut[i].pSp = (ULONG*)((INT)(pG->pRoom)->pRcut[i].pSp + (INT)pG->pRoom);
    }

    pG->pFree_work += Size;

    for (i = 0; i < (pG->pRoom)->nOmodel; i++)
    {
        (pG->pRoom)->pOmodel[i].Tim_adr = (ULONG*)((INT)(pG->pRoom)->pOmodel[i].Tim_adr + (INT)pG->pRoom);
        (pG->pRoom)->pOmodel[i].Tmd_adr = (ULONG*)((INT)(pG->pRoom)->pOmodel[i].Tmd_adr + (INT)pG->pRoom);
    }

    func_8002C7C8((INT)pG->SaveData.Cut_no);
    func_8001BBA4();
    func_80059E2C();
    func_80052CEC();
    func_8005A860();

    if ((pG->pRoom)->pVb0 != NULL)
    {
        pG->pFree_work = (UCHAR*)(pG->pRoom)->pVb0;
    }

    pG->pEm = (ENEMY_WORK*)&pG->Player;
    *(LONG*)&pG->Player.Routine_0 = PL_R0_INIT;
    func_8003BFC8((ENEMY_WORK*)&pG->Player);
    func_80053500();
    func_8005A074();
    func_80018E08();
    func_80049A74();
    func_8001AAA0();
    func_8004A66C();
    func_80049AA8();

    while (Room_set_task_wait != 0)
    {
        func_80031FB0(1);
    }
    func_8006931C();
}
