/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void addPrimToList(s32 *arg0, s32 *arg1) {
    *arg1 = (*arg1 & 0xFF000000) | (*arg0 & 0xFFFFFF);
    *arg0 = (*arg0 & 0xFF000000) | ((s32) arg1 & 0xFFFFFF);
}
