extern char gEspSlots[];

/**
 * Sets Transy and Free3 on every ESP slot matching the given effect id and type,
 * optionally requiring the slot's pMat to match too. Original source: Esp_ctrl4;
 * it walks all 96 slots of the table.
 */
void setEspSlotsTransYFree3(s32 id, s32 type, s16 transY, s16 free3, void *pMat) {
    u32 i;
    s8 *esp;

    i = 0;
    if (pMat != NULL) {
        id &= 0xFF;
        type &= 0xFF;
        for (; i < 96; i++) {
            esp = (s8 *)gEspSlots + i * 0x7C;
            if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type) && (*(void **)(esp + 0x6C) == pMat)) {
                *(s16 *)(esp + 6) = transY;
                *(s16 *)(esp + 0x12) = free3;
            }
        }
        return;
    }
    id &= 0xFF;
    type &= 0xFF;
    for (; i < 96; i++) {
        esp = (s8 *)gEspSlots + i * 0x7C;
        if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type)) {
            *(s16 *)(esp + 6) = transY;
            *(s16 *)(esp + 0x12) = free3;
        }
    }
}
