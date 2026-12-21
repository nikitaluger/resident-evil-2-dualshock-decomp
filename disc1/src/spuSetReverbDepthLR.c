struct SsRVol {
    s32 mode;
    u8 pad0[4];
    s16 left;
    s16 right;
    u8 pad1[12];
};
void spuSetReverbVolume(struct SsRVol *attr);

/**
 * Converts 0-127 left/right reverb depths into 15-bit SPU volumes and applies
 * both of them (mode mask 6) through spuSetReverbVolume.
 */
void spuSetReverbDepthLR(s16 depthLeft, s16 depthRight) {
    struct SsRVol attr;

    attr.mode = 6;
    attr.left = (depthLeft * 0x7FFF) / 127;
    attr.right = (depthRight * 0x7FFF) / 127;
    spuSetReverbVolume(&attr);
}
