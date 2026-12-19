extern s32 dsCQGetResult(s32, s32);
extern u8 *func_8008BF3C(s32 arg0, u8 *arg1);
extern s32 func_8008C1C4(s32 arg0, s32 arg1, s32 arg2);
extern u16 D_800988A8;
extern u8 D_800988AA;
extern u8 D_800D8CD8[];
extern u8 *gMovieResultPtr;

s32 func_80033440(s32 arg0) {
    u8 sp10;
    s32 count;
    u8 status;
    s32 cmd;

    count = 0;
    if (arg0 != 0) goto a8;
    cmd = 0x90;
    goto store;
ret0:
    return 0;
a8:
    cmd = 0xA8;
store:
    sp10 = cmd;
    goto main;

wait10:
    func_80085EA0(5);
    func_8008C1C4(1, 0, (s32)gMovieResultPtr);
    count++;
    status = *gMovieResultPtr;
    if (!(count < 0x25U)) {
        goto ret0;
    }
check:
    if (status & 0x10) goto wait10;
    if (status & 2) {
        count = 0;
        goto main;
    }
    count = 0;
wait2:
    func_80085EA0(5);
    func_8008C1C4(1, 0, (s32)gMovieResultPtr);
    count++;
    status = *gMovieResultPtr;
    if (!(count < 0x25U)) {
        goto ret0;
    }
    if (!(status & 2)) goto wait2;
    goto main;

main:
    func_8008C1C4(0xE, (s32)&sp10, (s32)gMovieResultPtr);
    status = *gMovieResultPtr;
    if (!(status & 0x15)) {
        func_80085EA0(3);
        func_8008BF3C((D_800988AA << 16) | D_800988A8, D_800D8CD8);
        count = 2;
        do {
            while (dsCQGetResult(1, 0) != count) {
            }
        } while (func_8008C1C4(0x15, (s32)D_800D8CD8, 0) == 0 || func_8008C1C4(9, 0, 0) == 0);
        return 1;
    }
    goto check;
}
