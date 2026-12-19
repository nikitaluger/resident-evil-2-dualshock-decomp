void func_800790D4(s32 arg0) {
    *D_800AB22C &= 0xFFF8FFFF;
    if (arg0 != 0) {
        *D_800AB22C |= 0x30000;
    } else {
        *D_800AB22C |= 0x50000;
    }
}
