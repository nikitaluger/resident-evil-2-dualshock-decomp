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
extern PadVibSlot *gPadVibDataPtr;
extern u8 gPadVibData[];

/**
 * Queues a simple controller vibration request when a free slot is available.
 * Stores the duration in both the time and power fields with the given attribute.
 */
void padVibSet0(s32 time, s32 attr) {
    if (padVibSlotCount(gPadVibData) < 0x20U && time != 0) {
        gPadVibDataPtr = (PadVibSlot *)padVibAllocSlot(gPadVibData);
        gPadVibDataPtr->active = 1;
        gPadVibDataPtr->time = time;
        gPadVibDataPtr->power = time != 0;
        gPadVibDataPtr->attr = attr;
        gPadVibDataPtr->unk6 = 0;
    }
}
