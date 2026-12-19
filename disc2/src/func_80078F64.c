/* identical to func_80078FAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AB1D8;
extern s32 D_800AB200;

void func_80078F64(s32 arg0, u32 arg1, s32 arg2) {
    if (arg2 == 0) {
        *(volatile u16 *)((arg0 * 2) + D_800AB1D8) = arg1;
    } else {
        *(volatile u16 *)((arg0 * 2) + D_800AB1D8) = arg1 >> D_800AB200;
    }
}
