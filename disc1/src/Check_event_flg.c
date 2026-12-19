/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 Check_event_flg(s32 arg0, u32 arg1) {
    return *(s32 *)(((arg1 >> 5) * 4) + arg0) & (0x80000000U >> (arg1 & 0x1F));
}
