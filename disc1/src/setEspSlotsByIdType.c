extern char gEspSlots[];

/**
 * Updates Transx and Free2 on all active ESP slots matching the given id and type, optionally
 * requiring the slot's pMat to match.
 */
void setEspSlotsByIdType(s32 id, s32 type, s16 transX, s8 free2, void *pMat) {
    u32 i;
    s8 *esp;

    i = 0;
    if (pMat != NULL) {
        id &= 0xFF;
        type &= 0xFF;
        for (; i < 96; i++) {
            esp = (s8 *)gEspSlots + i * 0x7C;
            if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type) && (*(void **)(esp + 0x6C) == pMat)) {
                *(s16 *)(esp + 4) = transX;
                *(s8 *)(esp + 0xB) = free2;
            }
        }
        return;
    }
    id &= 0xFF;
    type &= 0xFF;
    for (; i < 96; i++) {
        esp = (s8 *)gEspSlots + i * 0x7C;
        if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type)) {
            *(s16 *)(esp + 4) = transX;
            *(s8 *)(esp + 0xB) = free2;
        }
    }
}
