/* identical to func_80081368 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80084D60(s16 arg0, s16 arg1);
extern s32 D_800D7804;
extern u8 D_800DCBEF;
extern u8 D_800DCC20[];
s32 func_80081320(s16 arg0, s16 arg1, s32 arg2, void *arg3) {
    s32 temp_v1;
    u8 *src;
    u8 *dst;
    src = (u8 *)arg3;
    if (D_800DCC20[arg0] == 1) {
        func_80084D60(arg0, arg1);
        temp_v1 = (s32)((arg2 + (D_800DCBEF * 0x10)) << 0x10) >> 0xB;
        *(u8 *)(temp_v1 + D_800D7804 + 0) = src[0];
        *(u8 *)(temp_v1 + D_800D7804 + 1) = src[1];
        *(u8 *)(temp_v1 + D_800D7804 + 2) = src[2];
        *(u8 *)(temp_v1 + D_800D7804 + 3) = src[3];
        *(u8 *)(temp_v1 + D_800D7804 + 4) = src[4];
        *(u8 *)(temp_v1 + D_800D7804 + 5) = src[5];
        *(u8 *)(temp_v1 + D_800D7804 + 7) = src[7];
        *(u8 *)(temp_v1 + D_800D7804 + 6) = src[6];
        *(u8 *)(temp_v1 + D_800D7804 + 8) = src[8];
        *(u8 *)(temp_v1 + D_800D7804 + 9) = src[9];
        *(u8 *)(temp_v1 + D_800D7804 + 0xA) = src[0xA];
        *(u8 *)(temp_v1 + D_800D7804 + 0xB) = src[0xB];
        *(u8 *)(temp_v1 + D_800D7804 + 0xC) = src[0xC];
        *(u8 *)(temp_v1 + D_800D7804 + 0xD) = src[0xD];
        dst = (u8 *)(temp_v1 + D_800D7804);
        *(u16 *)(dst + 0x10) = *(u16 *)(src + 0x10);
        *(u16 *)(dst + 0x12) = *(u16 *)(src + 0x12);
        *(u16 *)(dst + 0x14) = *(u16 *)(src + 0x14);
        *(u16 *)(dst + 0x16) = *(u16 *)(src + 0x16);
        return 0;
    }
    return -1;
}
