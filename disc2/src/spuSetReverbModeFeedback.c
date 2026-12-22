/* identical to func_800812E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} GS;

extern GS gSpuReverbAttrScratch;
s32 spuSetReverbModeParam(s32 *);

/**
 * Sets the SPU reverb feedback value in the shared reverb attribute and applies it through
 * spuSetReverbModeParam.
 */
void spuSetReverbModeFeedback(s16 feedback) {
    gSpuReverbAttrScratch.f0 = 16;
    gSpuReverbAttrScratch.f10 = feedback;
    spuSetReverbModeParam(&gSpuReverbAttrScratch);
}
