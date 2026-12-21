typedef struct {
    /* 0x0 */ u8 active;   /* slot in use */
    /* 0x1 */ u8 power;    /* vibration power */
    /* 0x2 */ s16 mode;    /* vibration mode / attribute */
    /* 0x4 */ s16 frames;  /* duration in frames */
    /* 0x6 */ s16 step;    /* fade step, 0 for a constant vibration */
} PadVibSlot;

u8 *padVibGetFreeSlot(u8 *);
s32 padVibCountActive(u8 *);
extern PadVibSlot *gPadVibCurSlot0;
extern u8 gPadVibSlots0[];

/**
 * Starts a constant pad vibration: when the slot table has room and time is nonzero, claims the
 * next free slot and fills in active, duration, power, mode and a zero fade step.
 */
void padVibSet0(s32 time, s32 mode) {
    if (padVibCountActive(gPadVibSlots0) < 0x20U && time != 0) {
        gPadVibCurSlot0 = (PadVibSlot *)padVibGetFreeSlot(gPadVibSlots0);
        gPadVibCurSlot0->active = 1;
        gPadVibCurSlot0->frames = time;
        gPadVibCurSlot0->power = time != 0;
        gPadVibCurSlot0->mode = mode;
        gPadVibCurSlot0->step = 0;
    }
}
