typedef struct {
    u8 Get_item_id;
    u8 pad1[0x47B - 1];
    u8 Item_work_max;
} ItemGetWork;

typedef struct {
    u8 Id;
    u8 Num;
    u16 pad;
} ItemSlot;

typedef struct {
    u8 Item_max;
    u8 pad[7];
} ItemInfo;

extern u8 *gAotRecordPtr;
extern ItemGetWork gItemGet;
extern ItemInfo Item_info[];
extern ItemSlot Inventory[];
extern u8 gStatusSubRoutine;
extern u8 gStatus_Sub_rtn1;
extern u8 gStatus_Sub_rtn2;
extern u8 gStatus_Same_id_work_no;


s32 getEmptyItemSlot(s32 n);
s32 isItemBlockedOnLastSlot(u32 id);
s32 mojiSetMessage(u32 a, u32 b, s32 c, s32 d);

/**
 * Prepares an item pickup: gAotRecordPtr is the SCE_AOT of the item being taken and
 * gItemGet.Get_item_id its id. It counts free inventory slots, looks for an
 * existing stack with room, and sets the status screen's item-get step
 * (Sub_rtn0/Sub_rtn1/Sub_rtn2, Same_id_work_no) plus the message to display.
 * itemGetSequence then animates and stores the item.
 */
void initItemGetSequence(void) {
    s32 emptySlotCount;
    u8 *pAot;
    u8 *pData;
    u8 itemId;
    u32 slot;

    emptySlotCount = getEmptyItemSlot(1);
    slot = 0;
    pAot = (u8 *)gAotRecordPtr;

    /* SCE_AOT.Type at +1: bit 0x80 selects the extended data block at +0x14. */
    if (((u8 *)((s8 *)pAot + 1))[0] & 0x80) {
        pData = (u8 *)pAot + 0x14;
    } else {
        pData = (u8 *)pAot + 0xC;
    }

    itemId = gItemGet.Get_item_id;
    if (itemId == 0x52) {
        gStatusSubRoutine = 3;
        gStatus_Sub_rtn1 = 0x13;
        gStatus_Sub_rtn2 = 0;
        return;
    } else {
        if (itemId >= 20 && itemId <= 31) {
            do {
                if ((itemId == Inventory[slot].Id) && ((s32)Inventory[slot].Num <= (s32)((u32)Item_info[itemId].Item_max - (u32)*(u16 *)(pData + 2)))) {
                    goto found;
                }
                slot++;
            } while (slot < gItemGet.Item_work_max);
        }
        if (emptySlotCount > 0) {
            if (emptySlotCount != 1 || isItemBlockedOnLastSlot((u32)gItemGet.Get_item_id) == 0) {
                goto get;
            }
            mojiSetMessage(0xAF0010, 0xE400, 4, 0);
            goto done;
found:
            gStatus_Same_id_work_no = (u8)slot;
            gStatus_Sub_rtn2 = 1;
get:
            mojiSetMessage(0xAF0010, 0xE400, 0, 0);
            gStatus_Sub_rtn1 = 1;
        } else {
            mojiSetMessage(0xAF0010, 0xE400, 1, 0);
        }
    }
done:
    gStatusSubRoutine = 3;
}
