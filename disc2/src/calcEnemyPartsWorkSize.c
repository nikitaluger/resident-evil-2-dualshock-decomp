/* identical to calcEnemyPartsWorkSize in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Calculates the total work buffer size needed for an enemy's parts, including per-part headers and
 * model/primitive data.
 */
s32 calcEnemyPartsWorkSize(u8 *enemy) {
    s32 size = 0;
    s32 partCount = *(u8 *)(enemy + 0x107);
    u8 *part = *(u8 **)(enemy + 0x198);

    while (partCount--) {
        size += 12;
        size += *(s32 *)(*(u8 **)(part + 8) + 0x14) * 20;
        size += *(s32 *)(*(u8 **)(part + 0x10) + 0x14) * 26;
        part += 0xAC;
    }
    return size;
}
