/* identical to func_800973CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[4];
    u8 *f04;
    u8 pad08[0x18];
    u8 *f20;
    u8 pad24[0x22];
    u8 f46;
    u8 pad47[0x16];
    u8 f5D[6];
    u8 pad63[0x86];
    u8 fE9;
} S973CC;

/**
 * Builds the 6-entry pad slot assignment table from the configured source slots and per-index
 * limits, then marks the work state as complete.
 */
s32 buildPadSlotAssignment(S973CC *work) {
    s32 index;
    s32 count;
    s32 slot;
    s32 unused;
    s32 limit;
    u8 *src;

    index = 0;
    if (work->fE9 != 0) {
        
        do {
            src = work->f20;
            count = 0;
            slot = 5;
            do {
                if (*src++ == index) {
                    count++;
                }
                slot--;
            } while (slot >= 0);
            do { limit = work->f04[index * 5 + 2]; } while (0);
            src = work->f20;
            do { slot = 0; } while (0);
            if (limit == 0) {
                limit = 1;
            }
            do {
                if (*src++ == index) {
                    if (count < limit) {
                        work->f5D[slot] = -1;
                        count--;
                    } else {
                        work->f5D[slot] = index;
                    }
                }
                slot++;
            } while (slot < 6);
            index++;
            
        } while (index < work->fE9);
    }
    work->f46 = 0xFE;
    return 0;
}
