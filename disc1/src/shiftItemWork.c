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
    u8 pad9;
    u8 Equip_item_id;
    u8 padB[0xE04 - 0xB];
    u8 Equip_pending_no;
} ST_t;

extern G_t gGame;
extern ST_t gStatus;
void setItemWork(s32, s32, s32, s32);
void moveItemIcon(s32, s32);
void drawItemIcon(s32);

/**
 * Shifts the carried-item list by two slots and keeps the equipped-item index in sync. shiftDir 1
 * opens a two-slot gap at the front (list shifts up, equip index +2) for picking up a two-slot item; 0
 * closes it after the item is removed (list shifts down, equip index -2, or cleared to none). Redraws
 * the item icons as the entries move.
 */
void shiftItemWork(u32 shiftDir) {
    G_t *pGame;
    ST_t *pStatus;
    u32 slot;

    pGame = &gGame;
    pStatus = &gStatus;

    if (shiftDir == 1) {
        slot = pGame->Max_item_num - 2;
        do {
            slot--;
            pGame->Item_work[slot + 2].Id = pGame->Item_work[slot].Id;
            pGame->Item_work[slot + 2].Num = pGame->Item_work[slot].Num;
            pGame->Item_work[slot + 2].Size = pGame->Item_work[slot].Size;
            moveItemIcon((slot >> 1) + slot, (slot >> 1) + slot + 3);
        } while (slot != 0);
        if (((s32) pStatus->Equip_item_no < (s32) (pGame->Max_item_num - 2)) && (pStatus->Equip_item_no != 0x80)) {
            pStatus->Equip_item_no += 2;
            return;
        }
        goto fin;
    } else {
        slot = 0;
        do {
            u32 iconIdx = (slot >> 1) + slot;
            pGame->Item_work[slot].Id = pGame->Item_work[slot + 2].Id;
            pGame->Item_work[slot].Num = pGame->Item_work[slot + 2].Num;
            pGame->Item_work[slot].Size = pGame->Item_work[slot + 2].Size;
            moveItemIcon(iconIdx + 3, iconIdx);
            slot++;
        } while (slot < pGame->Max_item_num - 2);
        setItemWork(pGame->Max_item_num - 1, 0, 0, 0);
        drawItemIcon(0xB);
        setItemWork(pGame->Max_item_num - 2, 0, 0, 0);
        drawItemIcon(0xC);
        if ((pStatus->Equip_item_no < 2) || (pStatus->Equip_item_no == 0x80)) {
fin:
            pStatus->Equip_item_no = 0x80;
            pStatus->Equip_item_id = 0;
        } else {
            pStatus->Equip_item_no -= 2;
        }
    }
}
