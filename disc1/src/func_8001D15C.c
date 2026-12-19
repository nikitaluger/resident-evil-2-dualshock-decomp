/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gEspSlots[];

void func_8001D15C(s32 arg0, s8 arg1) {
    *(gEspSlots + ((arg0 & 0xFFFF) * 0x7C)) = arg1;
}
