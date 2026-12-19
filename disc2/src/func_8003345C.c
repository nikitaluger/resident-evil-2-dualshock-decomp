/* identical to func_80033440 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
extern s32 func_8008A87C(s32, s32);
extern u8 *func_8008BEF4(s32 arg0, u8 *arg1);
extern s32 func_8008C17C(s32 arg0, s32 arg1, s32 arg2);
extern u16 D_80098860;
extern u8 D_80098862;
extern u8 D_800D8C90[];
extern u8 *D_800DF2F0;

s32 func_8003345C(s32 arg0) {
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
    func_80085E58(5);
    func_8008C17C(1, 0, (s32)D_800DF2F0);
    count++;
    status = *D_800DF2F0;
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
    func_80085E58(5);
    func_8008C17C(1, 0, (s32)D_800DF2F0);
    count++;
    status = *D_800DF2F0;
    if (!(count < 0x25U)) {
        goto ret0;
    }
    if (!(status & 2)) goto wait2;
    goto main;

main:
    func_8008C17C(0xE, (s32)&sp10, (s32)D_800DF2F0);
    status = *D_800DF2F0;
    if (!(status & 0x15)) {
        func_80085E58(3);
        func_8008BEF4((D_80098862 << 16) | D_80098860, D_800D8C90);
        count = 2;
        do {
            while (func_8008A87C(1, 0) != count) {
            }
        } while (func_8008C17C(0x15, (s32)D_800D8C90, 0) == 0 || func_8008C17C(9, 0, 0) == 0);
        return 1;
    }
    goto check;
}
