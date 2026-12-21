extern s32 gReverbAttrMask[];
extern s16 gReverbDepthLeft;
extern s16 gReverbDepthRight;
s32 spuSetReverbModeParam(s32 *attr);

/**
 * Converts 0-127 left/right reverb depth into 15-bit SPU volume and applies it.
 * Fills the shared reverb attribute block with a depth-only mask (left|right)
 * and the two scaled depths, then hands it to spuSetReverbModeParam.
 */
void setSpuReverbDepth(s16 depthLeft, s16 depthRight) {
    s32 scaledLeft;
    s32 scaledRight;

    scaledLeft = depthLeft * 0x7FFF;
    scaledRight = depthRight * 0x7FFF;
    gReverbAttrMask[0] = 6;
    gReverbDepthLeft = scaledLeft / 127;
    gReverbDepthRight = scaledRight / 127;
    spuSetReverbModeParam(gReverbAttrMask);
}
