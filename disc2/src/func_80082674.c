/* identical to func_800826BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AB200;
extern s32 D_800AB6A8;
extern s32 D_800AB6AC;
extern void *D_800AB6B0;

s32 func_80082674(s32 arg0, void *arg1) {
    s32 shift_count;

    if (arg0 > 0) {
        shift_count = D_800AB200;
        *(u32 *)arg1 = 0x40001010;
        D_800AB6B0 = arg1;
        D_800AB6AC = 0;
        D_800AB6A8 = arg0;
        *(s32 *)((u8 *)arg1 + 4) = (0x10000 << shift_count) - 0x1010;
        return arg0;
    }
    return 0;
}
