/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void setFlagBit(s32 arg0, u32 arg1) {
    s32 *temp_a2;

    temp_a2 = ((arg1 >> 5) * 4) + arg0;
    *temp_a2 |= 0x80000000U >> (arg1 & 0x1F);
}
