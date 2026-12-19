s32 spuSetReverbModeParam(s32 *);

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
    u16 fA;
    s32 fC;
    s32 f10;
} GS;

extern GS D_800D4C50;

void func_800806C4(s16 arg0) {
    D_800D4C50.f0 = 8;
    D_800D4C50.fC = arg0;
    spuSetReverbModeParam(&D_800D4C50.f0);
}
