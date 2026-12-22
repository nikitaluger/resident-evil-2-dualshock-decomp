/* adapted from similar verified C in func_80071EB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Get_item_id;
    u8 pad1[0x47B - 1];
    u8 Max_item_num;
} GStruct;

typedef struct {
    u8 Id;
    u8 Num;
    u16 pad;
} INV;

typedef struct {
    u8 Item_max;
    u8 pad[7];
} ITEM;

extern u8 *g_pAotData;
extern GStruct gCurPickedItem;
extern ITEM gItemDataTable[];
extern INV g_itemIdBySlot[];
extern u8 gItemGetSequenceStep;
extern u8 fileScreenStep;
extern u8 D_800D5BAB;
extern u8 D_800D5BBF;


s32 findInventorySlot(s32 n);
s32 requiresMoreThanOneFreeSlot(u32 id);
s32 startMessage(u32 a, u32 b, s32 c, s32 d);

/**
 * Initialises the item-get sequence after a pickup: counts free inventory slots, looks for an existing
 * slot the item can stack into, decides between storing the item or showing the no-room/decline
 * message, and sets the sequence step and slot-mode state.
 */
void initItemGetSequence(void) {
    s32 freeSlots;
    u8 *pAot;
    u8 *pItemData;
    u8 itemId;
    u32 slot;

    freeSlots = findInventorySlot(1);
    slot = 0;
    pAot = (u8 *)g_pAotData;

    if (((u8 *)((s8 *)pAot + 1))[0] & 0x80) {
        pItemData = (u8 *)pAot + 0x14;
    } else {
        pItemData = (u8 *)pAot + 0xC;
    }

    itemId = gCurPickedItem.Get_item_id;
    if (itemId == 78) {
        gItemGetSequenceStep = 3;
        fileScreenStep = 0x13;
        D_800D5BAB = 0;
        return;
    } else {
        if (itemId >= 20 && itemId <= 31) {
            do {
                if ((itemId == g_itemIdBySlot[slot].Id) && ((s32)g_itemIdBySlot[slot].Num <= (s32)((u32)gItemDataTable[itemId].Item_max - (u32)*(u16 *)(pItemData + 2)))) {
                    goto found;
                }
                slot++;
            } while (slot < gCurPickedItem.Max_item_num);
        }
        if (freeSlots > 0) {
            if (freeSlots != 1 || requiresMoreThanOneFreeSlot((u32)gCurPickedItem.Get_item_id) == 0) {
                goto get;
            }
            startMessage(0xAF0010, 0xE400, 4, 0);
            goto done;
found:
            D_800D5BBF = (u8)slot;
            D_800D5BAB = 1;
get:
            startMessage(0xAF0010, 0xE400, 0, 0);
            fileScreenStep = 1;
        } else {
            startMessage(0xAF0010, 0xE400, 1, 0);
        }
    }
done:
    gItemGetSequenceStep = 3;
}
