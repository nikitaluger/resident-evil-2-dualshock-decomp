typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} S_func_8004FA28_arg0;

/**
 * Sloped-floor height helper for scaCheckFloor: the SCA entry's Type bits 4-5 pick an
 * edge of its rectangle (X or Z, near or far) and the distance from that edge is scaled
 * into a ramp height (450 per 540 units), clamped to [0, Low_y - High_y].
 */
s32 scaGetRampHeight(S_func_8004FA28_arg0 *pPos, s32 Low_y, s32 High_y, ScaData *pT_xz) {
    s32 height;
    s32 maxHeight;
    s32 slopeMode;

    slopeMode = (pT_xz->Type & 0x30) >> 4;
    switch (slopeMode) {
    case 0:
        height = ((pT_xz->X + pT_xz->W - pPos->vx) / 540) * 450;
        break;
    case 1:
        height = (pPos->vx - pT_xz->X) / 540 * 450;
        break;
    case 2:
        height = ((pT_xz->Z + pT_xz->D - pPos->vz) / 540) * 450;
        break;
    case 3:
        height = (pPos->vz - pT_xz->Z) / 540 * 450;
        break;
    }
    maxHeight = Low_y - High_y;
    if (maxHeight < height) {
        height = maxHeight;
    }
    if (height < 0) {
        height = 0;
    }
    return height;
}
