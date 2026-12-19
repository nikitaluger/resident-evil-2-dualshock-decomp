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
s32 func_80069668(s32);
void moveItemIcon(s32, s32);
void drawItemIcon(s32);

void removeInventoryItem(void) {
    u32 ctr;
    s32 no;
    G_t *pG;
    ST_t *pSt;

    no = func_80069668(0);
    pG = &gGame;
    pSt = &gStatus;
    ctr = no + 1;
    if (no == 9) {
        drawItemIcon(13);
        pG->Item_work[9].Id = 0;
        pG->Item_work[9].Num = 0;
        pG->Item_work[9].Size = 0;
    } else if ((no >= 0) && (ctr < 10)) {
        do {
            moveItemIcon((ctr >> 1) + ctr, ((ctr - 1) >> 1) + (ctr - 1));
            pG->Item_work[ctr - 1].Id = pG->Item_work[ctr].Id;
            pG->Item_work[ctr - 1].Num = pG->Item_work[ctr].Num;
            pG->Item_work[ctr - 1].Size = pG->Item_work[ctr].Size;
            if (pSt->Equip_item_no == ctr) {
                pSt->Equip_item_no--;
            }
            if (pSt->Equip_pending_no == ctr) {
                pSt->Equip_pending_no--;
            }
            ctr++;
        } while (ctr < pG->Max_item_num);
        drawItemIcon(((ctr - 1) >> 1) + (ctr - 1));
        pG->Item_work[ctr - 1].Id = 0;
        pG->Item_work[ctr - 1].Num = 0;
        pG->Item_work[ctr - 1].Size = 0;
    }
}
