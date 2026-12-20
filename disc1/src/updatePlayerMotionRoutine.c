s32 updateMotionSequence(void *, s32, s32, s32);
void stageSoundEffect(s32, void *);

/**
 * Three-state player motion routine: state 0 sets up motion 0x30005 (clears the lateral offsets,
 * raises the work flags and plays the character's stage sound), state 1 advances the sequence with
 * updateMotionSequence, and state 2 marks the action finished and clears the motion flags.
 */
void updatePlayerMotionRoutine(void *pWork, s32 arg1, s32 arg2) {
    u8 state = *(u8 *)((u8 *)pWork + 6);

    switch (state) {
    case 0:
        *(s32 *)((u8 *)pWork + 0x14C) = 0x30005;
        *(u8 *)((u8 *)pWork + 6) = 1;
        *(s32 *)((u8 *)pWork + 0x144) = 0;
        *(s16 *)((u8 *)pWork + 0x148) = 0;
        *(u8 *)((u8 *)pWork + 0x1D3) |= 0x80;
        if (*(u8 *)((u8 *)pWork + 5) == 0) {
            stageSoundEffect(0x4000001, (u8 *)pWork + 0x38);
        } else {
            stageSoundEffect(0x4010001, (u8 *)pWork + 0x38);
        }
        *(u8 *)((u8 *)pWork + 0x1C0) |= 0x12;
        *(s32 *)pWork &= ~4;
        /* fall through */
    case 1:
        *(u8 *)((u8 *)pWork + 6) += updateMotionSequence(pWork, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((u8 *)pWork + 4) = 1;
        *(u8 *)((u8 *)pWork + 0x1D3) = 0;
        *(u8 *)((u8 *)pWork + 0x1C0) &= 0xED;
        *(u16 *)((u8 *)pWork + 0x154) |= 2;
        break;
    }
}
