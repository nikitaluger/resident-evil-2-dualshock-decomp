/* identical to func_800806C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800806BC(s32 *);

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
    u16 fA;
    s32 fC;
    s32 f10;
} GS;

extern GS D_800D4C08;

void func_8008067C(s16 arg0) {
    D_800D4C08.f0 = 8;
    D_800D4C08.fC = arg0;
    func_800806BC(&D_800D4C08.f0);
}
