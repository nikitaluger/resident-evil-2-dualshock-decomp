/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 Sce_aot;
extern s8 nSceAot;

/**
 * "Clears the 32-word SCE AOT table and resets the active AOT entry count to zero. Called during room
 * runtime initialization before scene scripts are configured."
 */
void resetSceAot(void) {
    char *cursor;
    s32 remaining;

    cursor = &Sce_aot;
    remaining = 0x20;
    do {
        *(s32 *)cursor = 0;
        remaining -= 1;
        cursor += 4;
    } while (remaining != 0);
    nSceAot = 0;
}
