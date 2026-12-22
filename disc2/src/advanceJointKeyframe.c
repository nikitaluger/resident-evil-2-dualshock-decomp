typedef struct {
    u8 pad0[0x14C];
    u8 keyframeNo;   /* 0x14C: index into the keyframe list */
    u8 frameNo;      /* 0x14D: frame index inside the current keyframe */
    u8 pad14E[0x178 - 0x14E];
    s32 pFrame;      /* 0x178: address of the current frame entry */
} JointKeyWork;

/**
 * Advances a joint's keyframe animation cursor. Each 4-byte keyframe list entry
 * packs the offset of its frame data in the high half and the frame count in the
 * low half; the current frame address is stored in pFrame and the frame index is
 * bumped, wrapping to 0 and returning 1 when the keyframe is exhausted, else 0.
 */
s32 advanceJointKeyframe(JointKeyWork *pKey, s32 keyTable) {
    s32 ret;
    s32 entry;
    u32 packed;
    u8 frameNo;

    entry = keyTable + (pKey->keyframeNo * 4);
    packed = *(u32 *) entry;
    entry = keyTable + (packed >> 0x10) + (pKey->frameNo * 4);
    pKey->pFrame = entry;
    frameNo = pKey->frameNo + 1;
    packed &= 0xFFFF;
    pKey->frameNo = frameNo;
    if ((u32) (frameNo & 0xFF) < packed) {
        ret = 0;
    } else {
        pKey->frameNo = 0;
        ret = 1;
    }
    return ret;
}
