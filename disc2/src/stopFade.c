/* identical to stopFade in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
typedef struct { s16 f0; u8 pad[74]; } Slot_800DFC1C;
extern Slot_800DFC1C gFades[];

/**
 * Stops the specified fade slot by setting its state field to inactive (-1).
 */
void stopFade(s32 fadeIndex) {
    gFades[fadeIndex].f0 = -1;
}


