/* identical to func_800812E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} GS;

extern GS gSpuReverbAttr;
s32 spuSetReverbModeParam(s32 *);

void func_800812A0(s16 arg0) {
    gSpuReverbAttr.f0 = 16;
    gSpuReverbAttr.f10 = arg0;
    spuSetReverbModeParam(&gSpuReverbAttr);
}
