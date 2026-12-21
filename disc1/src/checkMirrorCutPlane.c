extern s16 gMirrorPlanePos;
extern s16 gMirrorClipMax;
extern s16 gMirrorClipMin;

/**
 * Tests whether the segment between the entity point and pPos crosses the mirror plane within the
 * mirror's extent: computes both endpoints' distances to the plane, rejects pairs on the same side,
 * interpolates the crossing coordinate, and returns whether it falls inside [gMirrorClipMin,
 * gMirrorClipMax). cutIndex selects the 8-byte entry being tested.
 */
u32 checkMirrorCutPlane(s8 *pEntity, u8 cutIndex, s8 *pPos) {
    u32 cutOfs;
    u32 inRange;
    s32 crossPos;
    s32 distB;
    s32 distA;

    cutOfs = (cutIndex << 3) & 0x3F8;
    distB = *(s32 *)(pPos - cutOfs + 8) - gMirrorPlanePos;
    distA = *(s32 *)(pEntity - cutOfs + 12) - gMirrorPlanePos;
    if ((distB ^ distA) < 0) {
        inRange = 0;
    } else {
        crossPos = (*(s32 *)((s8 *)cutOfs + (s32)pPos) - *(s32 *)((s8 *)cutOfs + (s32)pEntity + 4)) * distA / (distB + distA);
        crossPos += *(s32 *)((s8 *)cutOfs + (s32)pEntity + 4);
        inRange = (u32)(crossPos - gMirrorClipMin) < (u32)(gMirrorClipMax - gMirrorClipMin);
    }
    return inRange;
}
