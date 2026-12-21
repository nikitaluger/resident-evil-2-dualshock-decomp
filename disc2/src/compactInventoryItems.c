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
} GAME_WORK;

typedef struct {
    u8 pad0[8];
    u8 Equip_item_no;
    u8 pad9[0xE04 - 0x9];
    u8 Equip_pending_no;
} FILE_STATUS;

extern GAME_WORK gGpuWork;
extern FILE_STATUS g_statusScreenWork;
s32 findInventorySlot(s32);
void moveItemIcon(s32, s32);
void clearItemIcon(s32);

/**
 * Closes the first empty inventory slot by shifting every later item down one
 * place: each item's icon, its Id/Num/Size record and any equipped or pending
 * equip slot number move with it.  The last occupied slot is then cleared.
 */
void compactInventoryItems(void) {
    u32 slot;
    s32 emptySlot;
    GAME_WORK *pGame;
    FILE_STATUS *pStatus;

    emptySlot = findInventorySlot(0);
    pGame = &gGpuWork;
    pStatus = &g_statusScreenWork;
    slot = emptySlot + 1;
    if (emptySlot == 9) {
        clearItemIcon(13);
        pGame->Item_work[9].Id = 0;
        pGame->Item_work[9].Num = 0;
        pGame->Item_work[9].Size = 0;
    } else if ((emptySlot >= 0) && (slot < 10)) {
        do {
            moveItemIcon((slot >> 1) + slot, ((slot - 1) >> 1) + (slot - 1));
            pGame->Item_work[slot - 1].Id = pGame->Item_work[slot].Id;
            pGame->Item_work[slot - 1].Num = pGame->Item_work[slot].Num;
            pGame->Item_work[slot - 1].Size = pGame->Item_work[slot].Size;
            if (pStatus->Equip_item_no == slot) {
                pStatus->Equip_item_no--;
            }
            if (pStatus->Equip_pending_no == slot) {
                pStatus->Equip_pending_no--;
            }
            slot++;
        } while (slot < pGame->Max_item_num);
        clearItemIcon(((slot - 1) >> 1) + (slot - 1));
        pGame->Item_work[slot - 1].Id = 0;
        pGame->Item_work[slot - 1].Num = 0;
        pGame->Item_work[slot - 1].Size = 0;
    }
}
