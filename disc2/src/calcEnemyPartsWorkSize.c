/* identical to calcEnemyPartsWorkSize in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 calcEnemyPartsWorkSize(u8 *arg0) {
    s32 sum = 0;
    s32 n = *(u8 *)(arg0 + 0x107);
    u8 *e = *(u8 **)(arg0 + 0x198);

    while (n--) {
        sum += 12;
        sum += *(s32 *)(*(u8 **)(e + 8) + 0x14) * 20;
        sum += *(s32 *)(*(u8 **)(e + 0x10) + 0x14) * 26;
        e += 0xAC;
    }
    return sum;
}
