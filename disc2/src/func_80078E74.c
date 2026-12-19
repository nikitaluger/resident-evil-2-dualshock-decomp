/* identical to func_80078EBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800AB1F0;
extern s32 D_800AB1F4;
extern s32 D_800AB200;
void func_800788AC(s32 arg0, s32 arg1);
void func_80078BE4();

s32 func_80078E74(s32 arg0, s32 arg1) {
    if (D_800AB1F4 != 0) {
        func_800788AC(arg0, arg1);
        return arg1;
    }
    func_80078BE4(2, D_800AB1F0 << D_800AB200);
    func_80078BE4(1);
    func_80078BE4(3, arg0, arg1);
    return arg1;
}
