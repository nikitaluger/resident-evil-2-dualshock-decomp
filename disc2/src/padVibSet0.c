/* identical to func_8003947C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 active;
    u8 power;
    s16 attr;
    s16 time;
    s16 unk6;
} PadVibSlot;

u8 *padVibAllocSlot(u8 *);
s32 padVibSlotCount(u8 *);
extern PadVibSlot *D_800A2648;
extern u8 D_800EAA90[];

/**
 * Queues a simple controller vibration request when a free slot is available.
 * Stores the duration in both the time and power fields with the given attribute.
 */
void padVibSet0(s32 time, s32 attr) {
    if (padVibSlotCount(D_800EAA90) < 0x20U && time != 0) {
        D_800A2648 = (PadVibSlot *)padVibAllocSlot(D_800EAA90);
        D_800A2648->active = 1;
        D_800A2648->time = time;
        D_800A2648->power = time != 0;
        D_800A2648->attr = attr;
        D_800A2648->unk6 = 0;
    }
}
