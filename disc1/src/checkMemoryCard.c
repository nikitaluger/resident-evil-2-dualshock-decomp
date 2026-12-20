void func_801C35D8(void);
s32 func_801C3C1C(void);
s32 func_801C3D34(s32);
s32 func_801C3DA4(s32);

s32 checkMemoryCard(s32 arg0) {
    s32 count;
    s32 prev;
    s32 status;

    count = 8;
    prev = 0xFF;
    func_801C35D8();
    do {
        if (func_801C3DA4(arg0 * 0x10) != 0) {
            status = func_801C3C1C();
            if (status == 3) {
                return 3;
            }
            if (((status & 1) != 0) || (status != prev)) {
                prev = status;
            } else {
                break;
            }
        }
    } while (--count != 0);
    if (status == 2) {
        func_801C3D34(arg0);
        status = 0;
    }
    return status;
}
