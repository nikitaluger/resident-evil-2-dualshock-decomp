/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
typedef struct { s16 f0; u8 pad[74]; } Slot_800DFC1C;
extern Slot_800DFC1C gFadeWork[];

/**
 * Marks a fade-work slot as inactive by setting its status field to -1.
 */
void clearFadeSlot(s32 index) {
    gFadeWork[index].f0 = -1;
}


