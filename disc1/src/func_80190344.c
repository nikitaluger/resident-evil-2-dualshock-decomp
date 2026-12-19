/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */

typedef struct {
    char pad0[0x1B6];
    u16 m1B6;
    char pad1B8[0x34];
    u16 m1EC;
} Rec_func_80190344_func_801936BC;
extern Rec_func_80190344_func_801936BC dieDemo;

void func_80190344(void) {
    u16 temp_v0;

    temp_v0 = dieDemo.m1EC - 1;
    dieDemo.m1EC = temp_v0;
    if ((s16) temp_v0 < 0) {
        dieDemo.m1B6 = (u16) (dieDemo.m1B6 + 1);
    }
}
