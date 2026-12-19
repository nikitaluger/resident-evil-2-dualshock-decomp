/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800AB250;

void spuSetInTransfer(s32 arg0) {
    if (arg0 == 1) {
        D_800AB250 = 0;
        return;
    }
    D_800AB250 = 1;
}
