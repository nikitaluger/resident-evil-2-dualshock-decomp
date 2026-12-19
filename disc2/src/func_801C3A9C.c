/* identical to func_801C3A98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_801C35DC(void);
s32 func_801C3C20(void);
s32 func_801C3D38(s32);
s32 func_801C3DA8(s32);

s32 func_801C3A9C(s32 arg0) {
    s32 count;
    s32 prev;
    s32 status;

    count = 8;
    prev = 0xFF;
    func_801C35DC();
    do {
        if (func_801C3DA8(arg0 * 0x10) != 0) {
            status = func_801C3C20();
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
        func_801C3D38(arg0);
        status = 0;
    }
    return status;
}
