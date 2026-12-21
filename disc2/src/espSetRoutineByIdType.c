extern char gEspWorkArray[];

/**
 * Sets the routine/state byte for ESP work entries matching the given id and
 * type, optionally requiring a matching matrix/work pointer.
 */
u8 espSetRoutineByIdType(u8 id, u8 type, u16 routine, void *pMat) {
    u32 i;
    s8 *esp;

    if (pMat != NULL) {
        for (i = 0; i < 96; i++) {
            esp = (s8 *)gEspWorkArray + i * 0x7C;
            if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type) && (*(void **)(esp + 0x6C) == pMat)) {
                *(u8 *)(esp + 0) = (u8)routine;
            }
        }
    } else {
        for (i = 0; i < 96; i++) {
            esp = (s8 *)gEspWorkArray + i * 0x7C;
            if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type)) {
                *(u8 *)(esp + 0) = (u8)routine;
            }
        }
    }
}
