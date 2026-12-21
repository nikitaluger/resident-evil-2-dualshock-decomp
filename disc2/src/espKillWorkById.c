/* identical to espKillWorkById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
struct ESP_WORK {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    void *f6C;
    u8 pad70[0xC];
};

extern struct ESP_WORK gEspWorkArray[];

/**
 * Disables all ESP work entries matching the given type/id pair, optionally requiring a matching work
 * pointer when one is provided.
 */
void espKillWorkById(s32 typeId, s32 subId, void *workPtr) {
    u32 i;
    struct ESP_WORK *entry;

    i = 0;
    if (workPtr != NULL) {
        typeId &= 0xFF;
        subId &= 0xFF;
        entry = gEspWorkArray;
        do {
            if ((entry->f1C == typeId) && (entry->f1E == subId) && (entry->f6C == workPtr)) {
                entry->f1 = 0;
                entry->f0 = 0;
                entry->f18 = 0;
            }
            i++;
            entry++;
        } while (i < 0x60);
        return;
    }
    typeId &= 0xFF;
    subId &= 0xFF;
    entry = gEspWorkArray;
    do {
        if ((entry->f1C == typeId) && (entry->f1E == subId)) {
            entry->f1 = 0;
            entry->f0 = 0;
            entry->f18 = 0;
        }
        i++;
        entry++;
    } while (i < 0x60);
}
