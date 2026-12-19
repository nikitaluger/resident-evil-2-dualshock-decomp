extern s32 gSpuAddrShift;
extern s32 D_800AB6EC;
extern s32 D_800AB6F0;
extern void *D_800AB6F4;

s32 func_800826BC(s32 arg0, void *arg1) {
    s32 shift_count;

    if (arg0 > 0) {
        shift_count = gSpuAddrShift;
        *(u32 *)arg1 = 0x40001010;
        D_800AB6F4 = arg1;
        D_800AB6F0 = 0;
        D_800AB6EC = arg0;
        *(s32 *)((u8 *)arg1 + 4) = (0x10000 << shift_count) - 0x1010;
        return arg0;
    }
    return 0;
}
