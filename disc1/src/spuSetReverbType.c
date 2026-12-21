extern s32 gReverbAttrMask;
extern s32 gSpuReverbMode;
void spuSetReverbModeParam(s32 *arg0);
void spuSetReverbEnabled(s32 arg0, s32 arg1);

/**
 * Sets the SPU reverb mode from a signed selector: the magnitude is the mode (0-9) and a negative
 * value also asks to clear the reverb work area (bit 0x100). It stores the mask/mode pair and calls
 * spuSetReverbModeParam, disabling reverb first when the mode is 0. Returns the mode magnitude, or -1
 * when it is out of range.
 */
s16 spuSetReverbType(s16 arg0) {
    s16 var_v1;
    s32 var_a1;
    s32 var_v0;
    s16 result;

    var_a1 = 0;
    var_v1 = arg0;
    if ((s16)arg0 < 0) {
        var_a1 = 1;
        var_v1 = -arg0;
    }
    if ((u16)var_v1 < 0xAU) {
        gReverbAttrMask = 1;
        if (var_a1 != 0) {
            var_v0 = (var_v1 | 0x100) << 0x10;
        } else {
            var_v0 = var_v1 << 0x10;
        }
        gSpuReverbMode = var_v0 >> 0x10;
        result = var_v1;
        if (result == 0) {
            spuSetReverbEnabled(0, var_a1);
        }
        spuSetReverbModeParam(&gReverbAttrMask);
        return result;
    }
    return -1;
}
