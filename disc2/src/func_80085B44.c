/* identical to func_80085B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 func_80078FAC(s32 arg0, s32 arg1);
extern s16 D_800AB1F0;
extern s32 D_800AB200;

s32 func_80085B44(s32 arg0) {
    s16 temp_v0;

    if ((u32)(arg0 - 0x1010) > 0x7EFE8U) {
        return 0;
    }
    temp_v0 = func_80078FAC(-1, arg0);
    D_800AB1F0 = temp_v0;
    return (temp_v0 & 0xFFFF) << D_800AB200;
}
