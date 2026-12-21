typedef struct {
    u8 active;
    u8 pad1;
    s16 mode;
    s16 frames;
    s16 step;
    s16 value;
} PAD_VIB_SLOT;

extern PAD_VIB_SLOT *gPadVibCurSlot;
extern unsigned char gPadVibSlots[];

PAD_VIB_SLOT *padVibGetFreeSlot(unsigned char *);
int padVibCountActive(unsigned char *);

/**
 * Starts a pad vibration fade: allocates a free vibration slot (if any remain and duration is nonzero),
 * stores the duration/mode, and sets a fixed-point value ramp from start to end over the given frames.
 */
void padVibFadeSet(int duration, int start, int end, int mode) {
    PAD_VIB_SLOT *slot;

    if ((padVibCountActive(gPadVibSlots) < 0x20U) && (duration != 0)) {
        slot = padVibGetFreeSlot(gPadVibSlots);
        gPadVibCurSlot = slot;
        slot->active = 1;
        gPadVibCurSlot->frames = duration;
        gPadVibCurSlot->mode = mode;
        gPadVibCurSlot->value = (short) (start << 7);
        gPadVibCurSlot->step = (short) (((end - start) << 7) / duration);
    }
}
