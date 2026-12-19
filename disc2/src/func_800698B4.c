/* identical to func_800698B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern G_t D_800CC1A0;
extern ST_t D_800D5BA8;
void func_8006947C(s32, s32, s32, s32);
void func_80069D88(s32, s32);
void func_80069E54(s32);

void func_800698B4(u32 type) {
    G_t *pG;
    ST_t *pSt;
    u32 i;

    pG = &D_800CC1A0;
    pSt = &D_800D5BA8;

    if (type == 1) {
        i = pG->Max_item_num - 2;
        do {
            i--;
            pG->Item_work[i + 2].Id = pG->Item_work[i].Id;
            pG->Item_work[i + 2].Num = pG->Item_work[i].Num;
            pG->Item_work[i + 2].Size = pG->Item_work[i].Size;
            func_80069D88((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (((s32) pSt->Equip_item_no < (s32) (pG->Max_item_num - 2)) && (pSt->Equip_item_no != 0x80)) {
            pSt->Equip_item_no += 2;
            return;
        }
        goto fin;
    } else {
        i = 0;
        do {
            u32 base = (i >> 1) + i;
            pG->Item_work[i].Id = pG->Item_work[i + 2].Id;
            pG->Item_work[i].Num = pG->Item_work[i + 2].Num;
            pG->Item_work[i].Size = pG->Item_work[i + 2].Size;
            func_80069D88(base + 3, base);
            i++;
        } while (i < pG->Max_item_num - 2);
        func_8006947C(pG->Max_item_num - 1, 0, 0, 0);
        func_80069E54(0xB);
        func_8006947C(pG->Max_item_num - 2, 0, 0, 0);
        func_80069E54(0xC);
        if ((pSt->Equip_item_no < 2) || (pSt->Equip_item_no == 0x80)) {
fin:
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = 0;
        } else {
            pSt->Equip_item_no -= 2;
        }
    }
}
