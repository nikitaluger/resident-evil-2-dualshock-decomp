/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 D_800D5337;
extern char D_800D5338[];

void CdSyncCallback(s32 arg0, s32 arg1) {
    s32 i;

    i = 7;
    do {
        *(D_800D5338 + i) = *(u8 *) (arg1 + i);
    } while (i-- != 0);
    if ((arg0 & 0xFF) == 2) {
        D_800D5337 = 1;
        return;
    }
    D_800D5337 = 0;
}

