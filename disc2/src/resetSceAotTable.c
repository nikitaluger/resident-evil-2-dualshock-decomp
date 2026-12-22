/* identical to func_800530C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSceAotTable;
extern s8 gSceRegisteredPartCount;

/**
 * Clears all 32 SCE AOT table slots and resets the registered part count to zero.
 */
void resetSceAotTable(void) {
    char *entry;
    s32 remaining;

    entry = &gSceAotTable;
    remaining = 0x20;
    do {
        *(s32 *)entry = 0;
        remaining -= 1;
        entry += 4;
    } while (remaining != 0);
    gSceRegisteredPartCount = 0;
}
