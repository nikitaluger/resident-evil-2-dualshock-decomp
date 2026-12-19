s32 getClut(s32 arg0, s32 arg1);
void addPrimToList(void *arg0, void *arg1);
extern u16 gItemIconOfsX[];
extern u16 gItemIconOfsY[];
extern u8 gCbufId[];
extern u8 gMenuSelectIndex;
extern s16 gMenuPrimX;
extern s16 gMenuPrimY;
extern u8 D_800D6AA0[];
extern u8 D_800D6B18[];

/**
 * Draws the status-screen item list: primes one SPRT per item from the icon offset table (9 slots when
 * the extra item is present, else 8), shades the selected entry, and queues the section's draw-mode
 * primitives.
 */
void statusDrawItemList(s32 arg0) {
    s32 selIndex;
    s32 temp_s6;
    s32 temp_s7;
    void *temp_s5;
    u8 *var_s3;
    u8 *var_s1;
    s32 var_s0;
    s32 var_s1_2;
    u32 var_s2;
    u32 var_a2;
    u8 *var_s0_2;
    s32 temp_s4;
    s32 temp_fp;

    var_s3 = (u8 *)0x8019BA00;
    temp_s7 = gMenuPrimX;
    temp_s6 = gMenuPrimY;
    temp_s5 = (void *)((&gCbufId[0] - 0x23E0) + (gCbufId[0] << 5));
    selIndex = gMenuSelectIndex;
    if (arg0 != 0) {
        gItemIconOfsY[0] = 0x4D;
        var_s2 = 9;
    } else {
        gItemIconOfsY[0] = 0x38;
        var_s2 = 8;
    }
    if (gCbufId[0] != 0) {
        var_s3 += 0x14;
    }
    var_s1 = var_s3 + 0xA;
    var_s0 = var_s2 * 4;
    do {
        var_s0 -= 4;
        var_s2 -= 1;
        *(s16 *)(var_s1 - 2) = (s16)(*(u16 *)((u8 *)gItemIconOfsX + var_s0) + temp_s7);
        *(s16 *)var_s1 = (s16)(*(u16 *)((u8 *)gItemIconOfsY + var_s0) + temp_s6);
        addPrimToList(temp_s5, var_s3);
        var_s3 += 0x28;
        var_s1 += 0x28;
    } while (var_s2 >= 5);
    addPrimToList(temp_s5, (gCbufId[0] * 0xC) + D_800D6AA0);
    temp_fp = 0x40;
    temp_s4 = 0x80;
    var_s0_2 = var_s3 + 0xE;
    var_s1_2 = var_s2 * 4;
    var_a2 = selIndex * 4;
    do {
        var_s1_2 -= 4;
        if (var_s1_2 == (s32)var_a2) {
            *(u8 *)(var_s0_2 - 0xA) = temp_fp;
            *(u8 *)(var_s0_2 - 9) = temp_fp;
        } else {
            *(u8 *)(var_s0_2 - 0xA) = temp_s4;
            *(u8 *)(var_s0_2 - 9) = temp_s4;
        }
        *(u8 *)(var_s0_2 - 8) = temp_s4;
        *(s16 *)(var_s0_2 - 6) = (s16)(*(u16 *)((u8 *)gItemIconOfsX + var_s1_2) + temp_s7);
        *(s16 *)(var_s0_2 - 4) = (s16)(*(u16 *)((u8 *)gItemIconOfsY + var_s1_2) + temp_s6);
        *(s16 *)var_s0_2 = getClut(0x100, 0x1EA);
        addPrimToList(temp_s5, var_s3);
        var_s0_2 += 0x28;
        var_s3 += 0x28;
    } while (var_s1_2 != 0);
    addPrimToList(temp_s5, (gCbufId[0] * 0xC) + D_800D6B18);
}
