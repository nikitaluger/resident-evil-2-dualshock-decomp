/**
 * Pad driver callback that returns one byte of actuator/mode data for the current slot (index =
 * pWork[0x45] - 3). The mode byte pWork[0x36] selects the source: mode 0 reads the primary buffer at
 * pWork+0x28 after checking the 6-byte slot map at pWork+0x57; mode 0x4D reads the secondary buffer at
 * pWork+0x2C and returns 0xFF when out of range; any other mode returns the secondary buffer byte or
 * 0.
 */
u8 padGetActuatorData(u8 *pWork) {
    s32 index;
    u8 *pByte;
    u8 value;
    index = pWork[0x45] - 3;
    switch (pWork[0x36]) {
    case 0:
        if (index < 6) {
            if (*(pWork + index + 0x57) == 0) {
                return 0;
            }
        }
        if (index < pWork[0x34]) {
            pByte = (u8 *)(*(s32 *)(pWork + 0x28) + index);
            goto load;
        }
        return 0;
    load:
        return *pByte;
    case 0x4D:
        if (index < pWork[0x35]) {
            pByte = (u8 *)(*(s32 *)(pWork + 0x2C) + index);
            goto load;
        }
        return 0xFF;
    default:
        if (index < pWork[0x35]) {
            value = *(u8 *)(*(s32 *)(pWork + 0x2C) + index);
        } else {
            value = 0;
        }
        return value;
    }
}
