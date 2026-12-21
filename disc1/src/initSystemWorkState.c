/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800E2A78;
extern s32 D_800E2A7C;

/**
 * Clears two system work globals to zero during boot initialization, after FT4 primitive pool setup.
 */
void initSystemWorkState(void) {
    D_800E2A78 = 0;
    D_800E2A7C = 0;
}
