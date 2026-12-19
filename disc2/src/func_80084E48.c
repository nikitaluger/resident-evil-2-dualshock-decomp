/* identical to func_80084E90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;

u32 func_80084E48(u8 arg0) {
    if (arg0 >= 0x19 || arg0 == 0) {
        return 0xFF;
    }
    D_800D780C = arg0;
    return arg0;
}
