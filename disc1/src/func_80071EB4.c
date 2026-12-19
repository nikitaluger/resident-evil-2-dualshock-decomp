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

extern u8 *D_800CE5D8;
extern GStruct D_800D4231;
extern ITEM D_800A9E1C[];
extern INV D_800D4A3C[];
extern u8 D_800D5BF1;
extern u8 D_800D5BF2;
extern u8 D_800D5BF3;
extern u8 D_800D5C07;


s32 func_80069668(s32 n);
s32 func_80069590(u32 id);
s32 mojiSetMessage(u32 a, u32 b, s32 c, s32 d);

void func_80071EB4(void) {
    s32 num;
    u8 *pAot;
    u8 *pData;
    u8 i;
    u32 slot;

    num = func_80069668(1);
    slot = 0;
    pAot = (u8 *)D_800CE5D8;

    if (((u8 *)((s8 *)pAot + 1))[0] & 0x80) {
        pData = (u8 *)pAot + 0x14;
    } else {
        pData = (u8 *)pAot + 0xC;
    }

    i = D_800D4231.Get_item_id;
    if (i == 0x52) {
        D_800D5BF1 = 3;
        D_800D5BF2 = 0x13;
        D_800D5BF3 = 0;
        return;
    } else {
        if (i >= 20 && i <= 31) {
            do {
                if ((i == D_800D4A3C[slot].Id) && ((s32)D_800D4A3C[slot].Num <= (s32)((u32)D_800A9E1C[i].Item_max - (u32)*(u16 *)(pData + 2)))) {
                    goto found;
                }
                slot++;
            } while (slot < D_800D4231.Max_item_num);
        }
        if (num > 0) {
            if (num != 1 || func_80069590((u32)D_800D4231.Get_item_id) == 0) {
                goto get;
            }
            mojiSetMessage(0xAF0010, 0xE400, 4, 0);
            goto done;
found:
            D_800D5C07 = (u8)slot;
            D_800D5BF3 = 1;
get:
            mojiSetMessage(0xAF0010, 0xE400, 0, 0);
            D_800D5BF2 = 1;
        } else {
            mojiSetMessage(0xAF0010, 0xE400, 1, 0);
        }
    }
done:
    D_800D5BF1 = 3;
}
