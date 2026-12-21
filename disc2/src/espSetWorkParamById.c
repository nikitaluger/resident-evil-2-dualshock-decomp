/* identical to espSetWorkParamById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gEspWorkArray[];

/**
 * Updates two parameters on ESP work entries matching the given type/id pair, optionally requiring a
 * matching work pointer.
 */
void espSetWorkParamById(s32 typeId, s32 subId, s16 param4, s8 paramB, void *workPtr) {
    u32 i;
    s8 *entry;

    i = 0;
    if (workPtr != NULL) {
        typeId &= 0xFF;
        subId &= 0xFF;
        for (; i < 96; i++) {
            entry = (s8 *)gEspWorkArray + i * 0x7C;
            if ((*(u8 *)(entry + 0x1C) == typeId) && (*(u8 *)(entry + 0x1E) == subId) && (*(void **)(entry + 0x6C) == workPtr)) {
                *(s16 *)(entry + 4) = param4;
                *(s8 *)(entry + 0xB) = paramB;
            }
        }
        return;
    }
    typeId &= 0xFF;
    subId &= 0xFF;
    for (; i < 96; i++) {
        entry = (s8 *)gEspWorkArray + i * 0x7C;
        if ((*(u8 *)(entry + 0x1C) == typeId) && (*(u8 *)(entry + 0x1E) == subId)) {
            *(s16 *)(entry + 4) = param4;
            *(s8 *)(entry + 0xB) = paramB;
        }
    }
}
