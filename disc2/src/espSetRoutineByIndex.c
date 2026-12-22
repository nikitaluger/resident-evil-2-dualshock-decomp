/* identical to espSetRoutineByIndex in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gEspWorkArray[];

/**
 * Sets the routine/state byte (offset 0) of an ESP work entry selected by index.
 */
void espSetRoutineByIndex(s32 index, s8 routine) {
    *(gEspWorkArray + ((index & 0xFFFF) * 0x7C)) = routine;
}
