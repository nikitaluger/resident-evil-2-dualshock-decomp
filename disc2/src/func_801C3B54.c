/* identical to func_801C3B50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_801C35DC(void);
s32 waitCardEvents(void);
s32 func_801C3DB8(s32);

s32 func_801C3B54(s32 arg0) {
    s32 i;
    s32 result;

    i = 3;
    func_801C35DC();
    do {
        if (func_801C3DB8(arg0 * 0x10) != 0) {
            result = waitCardEvents();
            if (result == 0) {
                return 0;
            }
        }
    } while (--i != 0);
    return result;
}
