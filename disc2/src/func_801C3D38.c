/* identical to func_801C3D34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_801C3634(void);
s32 func_801C3DC8(s32);
s32 func_801C3CB8(void);

s32 func_801C3D38(s32 arg0) {
    s32 i;
    s32 result;

    i = 10;
    result = 2;
    func_801C3634();
    do {
        if (func_801C3DC8(arg0 * 0x10) != 0) {
            result = func_801C3CB8();
            if (result == 0) {
                break;
            }
        }
    } while (--i != 0);
    return result;
}
