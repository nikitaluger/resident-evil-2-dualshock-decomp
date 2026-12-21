/* identical to func_80052044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef void (*CODE_PTR)();
typedef struct ITEM_WORK { UCHAR Id, Num, Size, dummy; } ITEM_WORK;
typedef struct SCE_AOT { UCHAR Id, Type, nFloor, Super; SHORT X, Z; USHORT W, D; USHORT Data[0]; } SCE_AOT;
typedef struct SCE_ITEM_DATA { SHORT iItem, nItem, Item_flg; UCHAR Om_no, Action; } SCE_ITEM_DATA;
typedef struct OBJ_MODEL_WORK { ULONG Be_flg; UCHAR pad[500]; } OBJ_MODEL_WORK;
typedef struct VCUT { ULONG pad0; SHORT Xz[4][2]; } VCUT;
typedef struct SAVE_DATA_PART
{
    UCHAR pad0[0x234];
    SHORT Stage_no;
    SHORT Room_no;
    SHORT Cut_no;
    SHORT Room_no_old;
    SHORT Cut_no_old;
    UCHAR pad1[0x2D4 - 0x23E];
    ULONG Item_flg[8];
    ULONG Item_flg2[4];
    UCHAR pad2[0x44C - 0x304];
    ULONG Key_flg[2];
    ITEM_WORK Item_work[11];
} SAVE_DATA_PART;
typedef struct PLAYER_PART
{
    UCHAR pad[0x1D3];
    UCHAR Damage_cnt;
} PLAYER_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x2154];
    VCUT* Cccut_next;
    UCHAR pad1[0x2370 - 0x2158];
    SCE_AOT* Sce_aot[32];
    SCE_AOT* pAot_data;
    UCHAR pad2[0x39F0 - 0x23F4];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad3[0x3A0A - 0x39F8];
    UCHAR Next_cut_no;
    UCHAR pad4[0x3A10 - 0x3A0B];
    PLAYER_PART Player;
    UCHAR pad5[0x413C - 0x3A10 - 0x1D4];
    OBJ_MODEL_WORK Ob_model[32];
    UCHAR pad6[0x8049 - 0x803C];
    UCHAR Get_item_id;
    UCHAR pad7[0x8061 - 0x804A];
    UCHAR Front_func_rtn;
    UCHAR pad8[0x82B0 - 0x8062];
    CODE_PTR Front_func;
    UCHAR pad9[0x8400 - 0x82B4];
    SAVE_DATA_PART SaveData;
} GLOBAL;
typedef struct MOJI_PART { UCHAR Mess_flg, Mess_r_no0, Mess_type, Mess_item; } MOJI_PART;
typedef struct STATUS_PART { UCHAR pad[0x10]; UCHAR St_type; } STATUS_PART;
typedef struct GAME_PART
{
    UCHAR Doordemo_flg;
    UCHAR pad0[0x44 - 1];
    ULONG Stop_bak;
} GAME_PART;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern MOJI_PART D_800E873C;
#define Moji D_800E873C
extern STATUS_PART g_fileListX;
#define St g_fileListX
extern GAME_PART gDoorDemoFlag;
#define Game gDoorDemoFlag
extern SCE_AOT* gCurSceAot;
#define pCAot gCurSceAot
#define SCE_RET_NONE 0
#define SCE_HIKIDASHI_ASK 1
#define SCE_HIKIDASHI_CLOSEUP 35
#define ITEM_SLOT_PERSONAL 10
#define ITEM_00 0
#define ITEM_31 31
#define ITEM_48 48
#define STAGE_5 4
#define MESS_PRESET_TBL (1 << 8)
#define MESS_TBL_DESK_LOCKED 2
#define MESS_TBL_NOTHING_MORE 4
#define STOP_MASK 0xFF000000UL
#define OM_ENABLED (1UL << 0)
#define OM_FORCE_DRAW (1UL << 4)
#define STAT_PL_BUSY (1UL << 6)
#define STAT_STATUS_SCREEN (1UL << 15)
#define SE_BANK_ROOM 2
#define SE_2D 0
#define SoundEffect(bank, no, mode, pVec) soundEffect((((bank) << 24) | ((no) << 16) | (mode)), (pVec))
#define StatFlag(mask) (G.Status_flg & (mask))
#define pInventory(i) (pG->SaveData.Item_work[(i)])
VOID updateDrawerItemPickup(VOID);
LONG findItemSlotById(ULONG id);
LONG checkBitFlag(ULONG* p, ULONG x);
VOID soundEffect(ULONG code, VOID* pVec);
VOID startMessage(ULONG pos, ULONG attr, ULONG no, ULONG stop);
VOID setupCutAndRoomWork(USHORT cut);
/**
 * Handles the player interacting with a drawer object. If the drawer's item has not been taken yet and
 * the player holds its key, it starts the close-up item-pickup sequence; otherwise it shows the
 * "locked" or "nothing more" message. Always returns SCE_RET_NONE.
 */
ULONG checkDrawerAotTrigger(VOID* pAot)
{
    register GLOBAL* pG = &G;
    register USHORT* pDat = (USHORT*)pAot;      // drawer AOT data: key flag, item AOT index, camera cut
    register ULONG* Flg_addr;                   // taken-items flag table for the current stage
    SCE_ITEM_DATA* pItem;                       // item AOT data inside the drawer

    if (!G.Front_func && !G.Player.Damage_cnt && !StatFlag(STAT_STATUS_SCREEN | STAT_PL_BUSY) && G.Next_cut_no == G.SaveData.Cut_no)
    {
        // Item_flg (stages 0 to 3) or Item_flg2 (stage 4 and later) records the items already taken
        if (G.SaveData.Stage_no >= STAGE_5)
        {
            Flg_addr = pG->SaveData.Item_flg2;
        }
        else
        {
            Flg_addr = pG->SaveData.Item_flg;
        }

        // taken-flag index of the item AOT
        pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        if (!checkBitFlag(Flg_addr, (USHORT)pItem->Item_flg))
        {
            if (!checkBitFlag(pG->SaveData.Key_flg, pDat[0]))
            {
                if (findItemSlotById(ITEM_31) >= 0 || pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
                {
                    pG->pAot_data = pCAot;
                    pG->Front_func_rtn = SCE_HIKIDASHI_ASK;
                    pG->Front_func = updateDrawerItemPickup;
                }
                else
                {
                    startMessage(0, MESS_PRESET_TBL, MESS_TBL_DESK_LOCKED, STOP_MASK);
                }
            }
            else
            {
                pG->pAot_data = pCAot;
                SoundEffect(SE_BANK_ROOM, 0x28, SE_2D, NULL);
                pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
                pG->Ob_model[pItem->Om_no].Be_flg |= (OM_ENABLED | OM_FORCE_DRAW);
                setupCutAndRoomWork(pDat[2]);
                Game.Stop_bak = G.Stop_flg;
                G.Stop_flg |= STOP_MASK;
                G.Status_flg |= STAT_PL_BUSY;

                pG->Cccut_next->Xz[0][0] = -32700;
                pG->Cccut_next->Xz[1][0] = -32700;
                pG->Cccut_next->Xz[2][0] = -32600;
                pG->Cccut_next->Xz[3][0] = -32600;
                pG->Cccut_next->Xz[0][1] = -32700;
                pG->Cccut_next->Xz[1][1] = -32600;
                pG->Cccut_next->Xz[2][1] = -32600;
                pG->Cccut_next->Xz[3][1] = -32700;

                pG->Front_func_rtn = SCE_HIKIDASHI_CLOSEUP;
                pG->Front_func = updateDrawerItemPickup;
            }
        }
        else
        {
            startMessage(0, MESS_PRESET_TBL, MESS_TBL_NOTHING_MORE, STOP_MASK);
        }
    }
    return SCE_RET_NONE;
}
