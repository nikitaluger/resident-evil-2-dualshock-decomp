/* Partial candidate from function #17179869603 in project #4; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gPadVibDataPtr;
extern s32 *gPadVibSlot;
extern s8 gPadActuatorLevel;
extern s8 D_800CBBD9;
extern char gPadVibData[];
extern char gPadVibSlots[];

/**
 * Clears all pad vibration slot/data entries and resets the vibration buffer pointers and active
 * flags.
 */
void clearPadVibration(void) {
    s32 offset;
    u32 index;

    index = 0;
    offset = 0;
    do {
        *(gPadVibData + offset) = 0;
        *(gPadVibSlots + offset) = 0;
        index += 1;
        offset += 0xA;
    } while (index < 0x21U);
    gPadVibDataPtr = gPadVibData;
    gPadVibSlot = gPadVibSlots;
    D_800CBBD9 = 0;
    gPadActuatorLevel = 0;
}
