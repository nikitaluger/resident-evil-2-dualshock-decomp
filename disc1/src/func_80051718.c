extern s32 D_800C3B98;
extern u8 gGame[];
extern s32 gStopFlags;
extern u8 D_800D4249;
extern s32 D_800D4498;
extern u8 D_800E873C;

void mojiSetMessage(s32, s32, s32, s32);
void removeInventoryItem(void);

void func_80051718(void) {
    s32 temp_v1;
    u8 temp_v0;
    u8 *base = gGame;
    u8 *p2;

    if (D_800D4249 == 0) {
        if (!(D_800E873C & 0x80)) {
            if (!(D_800E873C & 1)) {
                *(s8 *)(base + D_800C3B98 * 4 + 0x8854) = 0;
                *(s8 *)(base + D_800C3B98 * 4 + 0x8856) = 0;
                removeInventoryItem();
            } else {
                *(s8 *)(base + D_800C3B98 * 4 + 0x8855) = 1;
            }
            *(s32 *)(base + 0x82B0) = 0;
        }
    } else {
        temp_v1 = D_800D4249 - 1;
        D_800C3B98 = temp_v1;
        if (!(D_800E873C & 0x80)) {
            p2 = base + temp_v1 * 4;
            temp_v0 = *(u8 *)(p2 + 0x8855) - 1;
            *(u8 *)(p2 + 0x8855) = temp_v0;
            if (!(temp_v0 & 0xFF)) {
                mojiSetMessage(0, 0x100, 9, 0xFF000000);
                gStopFlags |= 0xFF000000;
            } else {
                D_800D4498 = 0;
            }
            *(s8 *)(base + 0x8061) = 0;
        }
    }
}
