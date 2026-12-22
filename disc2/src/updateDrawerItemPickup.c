/* identical to func_800522CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
typedef struct SAVE_DATA_PART
{
    UCHAR pad0[0x238];
    SHORT Cut_no;
    SHORT Room_no_old;
    SHORT Cut_no_old;
    UCHAR pad1[0x44C - 0x23E];
    ULONG Key_flg[2];
    ITEM_WORK Item_work[11];
} SAVE_DATA_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x2370];
    SCE_AOT* Sce_aot[32];
    SCE_AOT* pAot_data;
    UCHAR pad1[0x39F0 - 0x23F4];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad2[0x413C - 0x39F8];
    OBJ_MODEL_WORK Ob_model[32];
    UCHAR pad3[0x8049 - 0x803C];
    UCHAR Get_item_id;
    UCHAR pad4[0x8061 - 0x804A];
    UCHAR Front_func_rtn;
    UCHAR pad5[0x82B0 - 0x8062];
    CODE_PTR Front_func;
    UCHAR pad6[0x8400 - 0x82B4];
    SAVE_DATA_PART SaveData;
} GLOBAL;
typedef struct MOJI_PART
{
    UCHAR Mess_flg;
    UCHAR Mess_r_no0;
    UCHAR Mess_type;
    UCHAR Mess_item;
} MOJI_PART;
typedef struct STATUS_PART
{
    UCHAR pad[0x10];
    UCHAR St_type;
} STATUS_PART;
typedef struct GAME_PART
{
    UCHAR Doordemo_flg;
} GAME_PART;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern MOJI_PART gItemUseFlags;
#define Moji gItemUseFlags
extern STATUS_PART gStatusWork;
#define St gStatusWork
extern GAME_PART gDoorDemoFlag;
#define Game gDoorDemoFlag
extern LONG gDrawerKeyItemSlot;
extern SCE_ITEM_DATA* gDrawerPickupItemData;
extern SCE_AOT* gDrawerPickupAot;
#define Key_work gDrawerKeyItemSlot
#define pItem_dat gDrawerPickupItemData
#define pAot gDrawerPickupAot
#define SCE_HIKIDASHI_IDLE 0
#define SCE_HIKIDASHI_ASK 1
#define SCE_HIKIDASHI_ANSWER 2
#define SCE_HIKIDASHI_CLOSE 4
#define SCE_HIKIDASHI_TAKE 5
#define ITEM_SLOT_PERSONAL 10
#define ITEM_00 0
#define ITEM_31 31
#define ITEM_48 48
#define MESS_PRESET_TBL (1 << 8)
#define MESS_TBL_DESK_KEY_ASK 3
#define MESS_TBL_KEY_USED 5
#define MESS_ON (1 << 7)
#define MESS_CANCEL (1 << 0)
#define STOP_MASK 0xFF000000UL
#define ST_TYPE_ITEM_GET 2
#define DOORDEMO_WAIT 1
#define OM_ENABLED (1UL << 0)
#define OM_FORCE_DRAW (1UL << 4)
#define STAT_PL_BUSY (1UL << 6)
#define STAT_CAM_LOCK (1UL << 8)
#define STAT_STATUS_SCREEN (1UL << 15)
#define SE_BANK_ROOM 2
#define SE_2D 0
#define SoundEffect(bank, no, mode, pVec) soundEffect((((bank) << 24) | ((no) << 16) | (mode)), (pVec))
#define MessageFlag(mask) (Moji.Mess_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define pInventory(i) (pG->SaveData.Item_work[(i)])
LONG findItemSlotById(ULONG id);
VOID compactInventoryItems(VOID);
VOID setBitFlag(ULONG* p, ULONG x);
VOID soundEffect(ULONG code, VOID* pVec);
VOID startMessage(ULONG pos, ULONG attr, ULONG no, ULONG stop);
VOID setupCutAndRoomWork(SHORT cut);
/**
 * Runs the front-end state machine for taking an item out of a desk drawer: shows the "use key?"
 * prompt, consumes the key on confirm, closes the drawer and hands the item to the player. It is
 * installed as G.Front_func by the drawer trigger handler and clears itself when the sequence ends.
 */
VOID updateDrawerItemPickup(VOID)
{
    GLOBAL* pG = &G;
    USHORT* pDat;                     // drawer AOT data: key flag, item AOT index

    pDat = pG->pAot_data->Data;
    switch (pG->Front_func_rtn)
    {
    case SCE_HIKIDASHI_IDLE:
        break;

    case SCE_HIKIDASHI_ASK:
        if (pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
        {
            Moji.Mess_item = ITEM_48;
        }
        else
        {
            Key_work = findItemSlotById(ITEM_31);
            Moji.Mess_item = ITEM_31;
        }
        startMessage(0, MESS_PRESET_TBL, MESS_TBL_DESK_KEY_ASK, STOP_MASK);
        pG->Front_func_rtn = SCE_HIKIDASHI_ANSWER;
        break;

    case SCE_HIKIDASHI_ANSWER:
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                setBitFlag(pG->SaveData.Key_flg, pDat[0]);
                SoundEffect(SE_BANK_ROOM, 0x27, SE_2D, NULL);
                if (pInventory(ITEM_SLOT_PERSONAL).Id == ITEM_48)
                {
                    Moji.Mess_item = ITEM_48;
                }
                else
                {
                    Moji.Mess_item = ITEM_31;
                    pInventory(Key_work).Num--;
                    if (pInventory(Key_work).Num == 0)
                    {
                        pInventory(Key_work).Size = 0;
                        pInventory(Key_work).Id = ITEM_00;
                    }
                    compactInventoryItems();
                }
                startMessage(0, MESS_PRESET_TBL, MESS_TBL_KEY_USED, STOP_MASK);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = SCE_HIKIDASHI_IDLE;
        }
        break;

    case SCE_HIKIDASHI_CLOSE:
        if (!StatFlag(STAT_STATUS_SCREEN))
        {
            G.Status_flg &= ~STAT_CAM_LOCK;
            pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~(OM_ENABLED | OM_FORCE_DRAW);
            pG->Front_func = NULL;
            pG->Front_func_rtn = SCE_HIKIDASHI_IDLE;
        }
        break;

    case SCE_HIKIDASHI_TAKE:
        pAot = pG->pAot_data;
        pItem_dat = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        pG->pAot_data = pG->Sce_aot[pDat[1]];
        St.St_type = ST_TYPE_ITEM_GET;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Doordemo_flg = DOORDEMO_WAIT;
        setupCutAndRoomWork(pG->SaveData.Cut_no_old);
        pG->SaveData.Cut_no = pG->SaveData.Cut_no_old;
        G.Status_flg |= STAT_CAM_LOCK;
        pG->Get_item_id = Moji.Mess_item = pItem_dat->iItem;
        pG->Front_func_rtn--;
        break;

    default:
        pG->Front_func_rtn--;
        break;
    }
}
