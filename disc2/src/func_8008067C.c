/* identical to func_800806C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 spuSetReverbModeParam(s32 *);

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
    u16 fA;
    s32 fC;
    s32 f10;
} GS;

extern GS gSpuReverbAttr;

void func_8008067C(s16 arg0) {
    gSpuReverbAttr.f0 = 8;
    gSpuReverbAttr.fC = arg0;
    spuSetReverbModeParam(&gSpuReverbAttr.f0);
}
