/* identical to func_80190344 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */

typedef struct {
    char pad0[0x1B6];
    u16 m1B6;
    char pad1B8[0x34];
    u16 m1EC;
} Rec_func_80190344_func_801936BC;
extern Rec_func_80190344_func_801936BC gDiedemoCamera;

void func_80190344(void) {
    u16 temp_v0;

    temp_v0 = gDiedemoCamera.m1EC - 1;
    gDiedemoCamera.m1EC = temp_v0;
    if ((s16) temp_v0 < 0) {
        gDiedemoCamera.m1B6 = (u16) (gDiedemoCamera.m1B6 + 1);
    }
}
