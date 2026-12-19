typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

typedef struct {
    u8 pad0[0x84C4];
    u8 Max_item_num;
    u8 pad84C5[0x8854 - 0x84C5];
    ITEM_WORK Item_work[10];
} G_t;

typedef struct {
    u8 pad0[8];
    u8 Equip_item_no;
    u8 pad9[0xE04 - 0x9];
    u8 Equip_pending_no;
} ST_t;

extern G_t gGame;
extern ST_t gStatus;
s32 getEmptyItemSlot(s32);
void moveItemIcon(s32, s32);
void drawItemIcon(s32);

/**
 * Removes the currently selected item from the inventory: the last slot is simply cleared, otherwise
 * every later item is shifted down one slot (with its icon moved), equipped/pending equipment indices
 * are fixed up, and the last slot is cleared.
 */
void removeInventoryItem(void) {
    u32 slot;
    s32 item_no;
    G_t *pG;
    ST_t *pSt;

    item_no = getEmptyItemSlot(0);
    pG = &gGame;
    pSt = &gStatus;
    slot = item_no + 1;
    if (item_no == 9) {
        drawItemIcon(13);
        pG->Item_work[9].Id = 0;
        pG->Item_work[9].Num = 0;
        pG->Item_work[9].Size = 0;
    } else if ((item_no >= 0) && (slot < 10)) {
        do {
            moveItemIcon((slot >> 1) + slot, ((slot - 1) >> 1) + (slot - 1));
            pG->Item_work[slot - 1].Id = pG->Item_work[slot].Id;
            pG->Item_work[slot - 1].Num = pG->Item_work[slot].Num;
            pG->Item_work[slot - 1].Size = pG->Item_work[slot].Size;
            if (pSt->Equip_item_no == slot) {
                pSt->Equip_item_no--;
            }
            if (pSt->Equip_pending_no == slot) {
                pSt->Equip_pending_no--;
            }
            slot++;
        } while (slot < pG->Max_item_num);
        drawItemIcon(((slot - 1) >> 1) + (slot - 1));
        pG->Item_work[slot - 1].Id = 0;
        pG->Item_work[slot - 1].Num = 0;
        pG->Item_work[slot - 1].Size = 0;
    }
}
