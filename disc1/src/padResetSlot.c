/* Resets a pad slot structure when its busy flag (offset 0x49) is set: clears state fields and fills 6 bytes at offset 0x5D with 0xFF. */ void padResetSlot(u8 *pPad) {
    s32 count;
    u8 *pFill;
    s32 fillByte;

    if (pPad[0x49] != 0) {
        pFill = pPad + 0x5D;
        fillByte = 0xFF;
        count = 5;
        pPad[0x49] = 0;
        pPad[0x46] = 0;
        *(s16 *)(pPad + 0xE6) = 0;
        *(s32 *)(pPad + 0x14) = 0;
        *(s32 *)(pPad + 0x18) = 0;
        pPad[0xE3] = 0;
        pPad[0xE4] = 0;
        *(s16 *)(pPad + 0xE6) = 0;
        pPad[0xE9] = 0;
        pPad[0xEA] = 0;
        *(s32 *)pPad = 0;
        *(s32 *)(pPad + 4) = 0;
        *(s32 *)(pPad + 8) = 0;
        do {
            *pFill = fillByte;
            count -= 1;
            pFill += 1;
        } while (count >= 0);
    }
}
