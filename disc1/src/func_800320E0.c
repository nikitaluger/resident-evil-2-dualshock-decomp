/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char D_800D76A4[];

void func_800320E0(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 << 7;
    *(u16 *) (D_800D76A4 + temp_a0) = *(u16 *) (D_800D76A4 + temp_a0) | 0x40;
}


