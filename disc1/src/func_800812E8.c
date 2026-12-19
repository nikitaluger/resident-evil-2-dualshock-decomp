typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} GS;

extern GS D_800D4C50;
s32 spuSetReverbModeParam(s32 *);

void func_800812E8(s16 arg0) {
    D_800D4C50.f0 = 16;
    D_800D4C50.f10 = arg0;
    spuSetReverbModeParam(&D_800D4C50);
}
