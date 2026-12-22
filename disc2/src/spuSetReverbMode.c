/* identical to func_80081164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuReverbAttrScratch;
extern s32 gSpuReverbMode;
void spuSetReverbModeParam(s32 *arg0);
void spuSetReverbEnable(s32 arg0, s32 arg1);

/**
 * Sets the SPU reverb mode (0-9) by building a reverb attribute request.
 * Negative modes use the absolute mode value and request work-area clear (bit 0x100).
 * Mode 0 also disables reverb; invalid modes return -1.
 */
s16 spuSetReverbMode(s16 mode) {
    s16 absMode;
    s32 clearWorkArea;
    s32 modeWord;
    s16 result;

    clearWorkArea = 0;
    absMode = mode;
    if ((s16)mode < 0) {
        clearWorkArea = 1;
        absMode = -mode;
    }
    if ((u16)absMode < 0xAU) {
        gSpuReverbAttrScratch = 1;
        if (clearWorkArea != 0) {
            modeWord = (absMode | 0x100) << 0x10;
        } else {
            modeWord = absMode << 0x10;
        }
        gSpuReverbMode = modeWord >> 0x10;
        result = absMode;
        if (result == 0) {
            spuSetReverbEnable(0, clearWorkArea);
        }
        spuSetReverbModeParam(&gSpuReverbAttrScratch);
        return result;
    }
    return -1;
}
