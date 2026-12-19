/* identical to func_800627DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800627B4(u8 *arg0) {
    u8 *temp_v1;
    u8 temp_v0;

    temp_v1 = *(u8 **)(arg0 + 0x1B4);
    if (temp_v1[0x1D3] != 0) {
        *(s16 *)(arg0 + 6) = 3;
        return;
    }
    if (*(s16 *)(temp_v1 + 0x156) < 0) {
        *(s16 *)(arg0 + 6) = 3;
        return;
    }
    if (!(*(u16 *)(temp_v1 + 0x10E) & 0x2000)) {
        temp_v0 = arg0[0x16B] - 1;
        arg0[0x16B] = temp_v0;
        if ((s8)temp_v0 >= 0) {
            *(s16 *)(arg0 + 6) = 2;
            return;
        }
        *(s16 *)(arg0 + 6) = 2;
        arg0[0x16B] = 0xD;
        return;
    }
    if ((*(u16 *)(arg0 + 0x10E) & 1) && (*(u16 *)(arg0 + 0x154) & 0x2000)) {
        temp_v0 = arg0[0x16B] - 1;
        arg0[0x16B] = temp_v0;
        if ((s8)temp_v0 >= 0) {
            *(s16 *)(arg0 + 6) = 2;
            return;
        }
        *(s16 *)(arg0 + 6) = 2;
        arg0[0x16B] = 0xD;
        return;
    }
    if ((*(s16 *)(temp_v1 + 0x156) < 0) || (*(u16 *)(temp_v1 + 0x10E) & 0x2000)) {
        *(s16 *)(arg0 + 6) = 3;
    }
}
