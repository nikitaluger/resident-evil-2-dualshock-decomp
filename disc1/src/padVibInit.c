/* identical to func_800396B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
/* Partial candidate from function #17179869603 in project #4; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gPadVibCurSlot0;
extern s32 *gPadVibCurSlot;
extern s8 gPadActuatorLevel;
extern s8 D_800CBC21;
extern char gPadVibSlots0[];
extern char gPadVibSlots[];

/**
 * Resets the pad vibration engine: it clears the state byte of each of the 0x21 slot records in both
 * vibration slot arrays, makes slot 0 current for each array, and clears the two global vibration
 * state bytes. Called when a room, movie or player state (re)starts.
 */
void padVibInit(void) {
    s32 slotOffset;
    u32 slotIndex;

    slotIndex = 0;
    slotOffset = 0;
    do {
        *(gPadVibSlots0 + slotOffset) = 0;
        *(gPadVibSlots + slotOffset) = 0;
        slotIndex += 1;
        slotOffset += 0xA;
    } while (slotIndex < 0x21U);
    gPadVibCurSlot0 = gPadVibSlots0;
    gPadVibCurSlot = gPadVibSlots;
    D_800CBC21 = 0;
    gPadActuatorLevel = 0;
}
