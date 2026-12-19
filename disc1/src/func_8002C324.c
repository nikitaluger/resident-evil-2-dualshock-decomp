/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
typedef struct { s16 f0; u8 pad[74]; } Slot_800DFC1C;
extern Slot_800DFC1C D_800DFC1C[];

void func_8002C324(s32 arg0) {
    D_800DFC1C[arg0].f0 = -1;
}


