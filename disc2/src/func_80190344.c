/* identical to func_80190344 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */

typedef struct {
    char pad0[0x1B6];
    u16 m1B6;
    char pad1B8[0x34];
    u16 m1EC;
} Rec_func_80190344_func_801936BC;
extern Rec_func_80190344_func_801936BC D_801936BC;

void func_80190344(void) {
    u16 temp_v0;

    temp_v0 = D_801936BC.m1EC - 1;
    D_801936BC.m1EC = temp_v0;
    if ((s16) temp_v0 < 0) {
        D_801936BC.m1B6 = (u16) (D_801936BC.m1B6 + 1);
    }
}
