/* identical to func_8002EA40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gMirrorAngle;
extern s16 gMirrorBoundMax;
extern s16 gMirrorBoundMin;

/**
 * Checks whether a point is visible in the mirror by testing mirror-plane side and whether the
 * projected intersection falls within the mirror bounds.
 */
u32 CheckMirrorVisible(s8 *mirrorView, u8 mirrorMode, s8 *point) {
    u32 axisOffset;
    u32 visible;
    s32 intersect;
    s32 pointDist;
    s32 viewDist;

    axisOffset = (mirrorMode << 3) & 0x3F8;
    pointDist = *(s32 *)(point - axisOffset + 8) - gMirrorAngle;
    viewDist = *(s32 *)(mirrorView - axisOffset + 12) - gMirrorAngle;
    if ((pointDist ^ viewDist) < 0) {
        visible = 0;
    } else {
        intersect = (*(s32 *)((s8 *)axisOffset + (s32)point) - *(s32 *)((s8 *)axisOffset + (s32)mirrorView + 4)) * viewDist / (pointDist + viewDist);
        intersect += *(s32 *)((s8 *)axisOffset + (s32)mirrorView + 4);
        visible = (u32)(intersect - gMirrorBoundMin) < (u32)(gMirrorBoundMax - gMirrorBoundMin);
    }
    return visible;
}
