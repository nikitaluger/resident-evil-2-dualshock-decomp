typedef struct {
    u8 pad0[0x14C];
    u8 trackIndex;
    u8 keyIndex;
    u8 pad14E[0x178 - 0x14E];
    s32 keyframe;
} JointKeyState;

/**
 * Advances a joint's keyframe cursor: looks up the track's packed offset/count
 * entry, points the joint at the next keyframe, and wraps the key index
 * (returning 1) once the track's key count is reached.
 */
s32 advanceJointKeyframe(JointKeyState *state, s32 trackTable) {
    s32 ret;
    s32 entry;
    u32 packed;
    u8 nextKey;

    entry = trackTable + (state->trackIndex * 4);
    packed = *(u32 *) entry;
    entry = trackTable + (packed >> 0x10) + (state->keyIndex * 4);
    state->keyframe = entry;
    nextKey = state->keyIndex + 1;
    packed &= 0xFFFF;
    state->keyIndex = nextKey;
    if ((u32) (nextKey & 0xFF) < packed) {
        ret = 0;
    } else {
        state->keyIndex = 0;
        ret = 1;
    }
    return ret;
}
