/* identical to func_800693D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318();
void func_8003108C();
extern u8 D_800A9DD9[];
extern char D_800D48A4[];

void func_800693D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp;
    s32 flags;

    temp = D_800A9DD9[arg3 * 8] & 0xF;
    arg2 |= 0x4000;
    if ((temp != 0) && (func_80077318(&D_800D48A4, temp) != 0)) {
        func_8003108C(arg0, arg1, arg2, temp + 0x81);
    } else {
        func_8003108C(arg0, arg1, arg2, arg3);
    }
}
