/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800E2A30;
extern s32 D_800E2A34;

/**
 * Clears the two 32-bit main-module work words during system initialization. Called once from
 * initSystem; no other code reads them.
 */
void initMainWork(void) {
    D_800E2A30 = 0;
    D_800E2A34 = 0;
}
