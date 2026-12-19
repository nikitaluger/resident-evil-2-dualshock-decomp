/* identical to func_800790D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800AB1E8;
void func_8007908C(s32 arg0) {
    *D_800AB1E8 &= 0xFFF8FFFF;
    if (arg0 != 0) {
        *D_800AB1E8 |= 0x30000;
    } else {
        *D_800AB1E8 |= 0x50000;
    }
}
