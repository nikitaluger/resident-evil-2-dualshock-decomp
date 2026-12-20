typedef struct {
    u16 state;
    u16 timer;
    s32 f4;
    s32 handle;
    u8 padC[4];
    s32 f10;
    u8 pad14[0x30];
    s32 f44;
    u8 pad48[0x38];
} CdAsyncSlot;

extern CdAsyncSlot gCdAsyncSlots[3];
extern u8 *gCurCdAsyncSlot;
s32 func_80095744(s32 a, s32 b, s32 c);
s32 func_80095764(s32 a);
s32 func_800957A4();
s32 func_800957B4();

/**
 * Services the three CD async slots, updating each slot's BIOS event state (open/close/timeout)
 * and storing the current slot pointer for the kernel callbacks.
 */
void updateCdAsyncSlots(void) {
    CdAsyncSlot *slot;
    u16 timer;

    slot = gCdAsyncSlots;
    do {
        do { gCurCdAsyncSlot = (u8 *)slot; } while (0);
        switch (slot->state) {
        case 2:
            func_800957A4();
            slot->handle = func_80095744(slot->f4, slot->f10, slot->f44);
            func_800957B4();
            slot->state = 0x7F;
            func_80095764(slot->handle);
            break;
        case 1:
            timer = --slot->timer;
            if ((s16)timer <= 0) {
                slot->state = 0x7F;
                func_80095764(slot->handle);
            }
            break;
        case 4:
            slot->state = 0x7F;
            func_80095764(slot->handle);
            break;
        }
        slot++;
    } while (slot < gCdAsyncSlots + 3);
}
