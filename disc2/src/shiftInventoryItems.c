typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 dummy;
} ITEM_WORK;

typedef struct {
    u8 pad0[0x208];
    u8 Max_item_num;
    u8 pad209[0x598 - 0x209];
    ITEM_WORK Item_work[11];
} SAVE_DATA;

typedef struct {
    u8 pad0[0x82BC];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct {
    u8 pad0[8];
    u8 Equip_item_no;
    u8 Equip_item_no_old;
    u8 Equip_item_id;
} STATUS;

extern GLOBAL gGpuWork;
extern STATUS g_statusScreenWork;
void setInventoryItem(s32, s32, s32, s32);
void moveItemIcon(s32, s32);
void clearItemIcon(s32);

/**
 * Opens or closes two slots at the front of the carried item list and slides
 * the item-screen icons to follow.  type 1 makes room for a two-slot item;
 * any other type removes the first two slots.  The equipped-item index moves
 * with its item, or is cleared when the item leaves the list.
 */
void shiftInventoryItems(u32 type) {
    GLOBAL *pGame;
    STATUS *pStatus;
    u32 idx;

    pGame = &gGpuWork;
    pStatus = &g_statusScreenWork;

    if (type == 1) {
        idx = pGame->SaveData.Max_item_num - 2;
        do {
            idx--;
            pGame->SaveData.Item_work[idx + 2].Id = pGame->SaveData.Item_work[idx].Id;
            pGame->SaveData.Item_work[idx + 2].Num = pGame->SaveData.Item_work[idx].Num;
            pGame->SaveData.Item_work[idx + 2].Size = pGame->SaveData.Item_work[idx].Size;
            moveItemIcon((idx >> 1) + idx, (idx >> 1) + idx + 3);
        } while (idx != 0);
        if (((s32) pStatus->Equip_item_no < (s32) (pGame->SaveData.Max_item_num - 2)) && (pStatus->Equip_item_no != 0x80)) {
            pStatus->Equip_item_no += 2;
            return;
        }
        goto fin;
    } else {
        idx = 0;
        do {
            u32 iconSlot = (idx >> 1) + idx;
            pGame->SaveData.Item_work[idx].Id = pGame->SaveData.Item_work[idx + 2].Id;
            pGame->SaveData.Item_work[idx].Num = pGame->SaveData.Item_work[idx + 2].Num;
            pGame->SaveData.Item_work[idx].Size = pGame->SaveData.Item_work[idx + 2].Size;
            moveItemIcon(iconSlot + 3, iconSlot);
            idx++;
        } while (idx < pGame->SaveData.Max_item_num - 2);
        setInventoryItem(pGame->SaveData.Max_item_num - 1, 0, 0, 0);
        clearItemIcon(0xB);
        setInventoryItem(pGame->SaveData.Max_item_num - 2, 0, 0, 0);
        clearItemIcon(0xC);
        if ((pStatus->Equip_item_no < 2) || (pStatus->Equip_item_no == 0x80)) {
fin:
            pStatus->Equip_item_no = 0x80;
            pStatus->Equip_item_id = 0;
        } else {
            pStatus->Equip_item_no -= 2;
        }
    }
}
