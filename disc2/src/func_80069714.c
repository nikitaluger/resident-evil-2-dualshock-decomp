/* identical to func_80069714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern G_t D_800CC1A0;
extern ST_t D_800D5BA8;
s32 func_80069668(s32);
void func_80069D88(s32, s32);
void func_80069E54(s32);

void func_80069714(void) {
    u32 ctr;
    s32 no;
    G_t *pG;
    ST_t *pSt;

    no = func_80069668(0);
    pG = &D_800CC1A0;
    pSt = &D_800D5BA8;
    ctr = no + 1;
    if (no == 9) {
        func_80069E54(13);
        pG->Item_work[9].Id = 0;
        pG->Item_work[9].Num = 0;
        pG->Item_work[9].Size = 0;
    } else if ((no >= 0) && (ctr < 10)) {
        do {
            func_80069D88((ctr >> 1) + ctr, ((ctr - 1) >> 1) + (ctr - 1));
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
        func_80069E54(((ctr - 1) >> 1) + (ctr - 1));
        pG->Item_work[ctr - 1].Id = 0;
        pG->Item_work[ctr - 1].Num = 0;
        pG->Item_work[ctr - 1].Size = 0;
    }
}
