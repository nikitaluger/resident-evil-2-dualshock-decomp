/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 cdDriveStatus;

u8 cdGetStatus(void) {
    return cdDriveStatus;
}
