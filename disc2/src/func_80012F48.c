/* identical to func_80012F48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB90[];
extern s8 D_800D52B9;
void func_8008CC30(s32 arg0);
s32 func_8008A338(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007CE28(s32 arg0, s32 arg1, s32 arg2);
void func_80013B4C(s32 arg0);

void func_80012F48(void) {
    func_8008CC30(0);
    while (func_8008A338(9, 0, 0, -1) == 0) {
    }
    D_800D52B9 = 0;
    (*(s32 *)((0 << 2) + (u8 *)D_800CFB90)) &= ~0x20;
    func_8007CE28(0, 0, 0);
    func_80013B4C(0);
}
