#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK moveByFacingXZ(void *, M2C_UNK);
s32 updateMotionSequence(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK stageSoundEffect(s32, void *);

/**
 * Player action that performs a short sideways step. On start it sets the lateral speed and step
 * animation, plays the matching stage sound, then each frame advances the motion sequence and finally
 * clears the action flags.
 */
void plSideStepAction(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u8 state;

    state = M2C_FIELD(arg0, u8 *, 6);
    switch (state) {
    case 0:
        M2C_FIELD(arg0, u8 *, 6) = 1U;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
        M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((M2C_FIELD(arg0, u8 *, 5) & 1) + 0x30003);
        M2C_FIELD(arg0, s32 *, 0x144) = (s32) (((M2C_FIELD(arg0, u8 *, 5) & 1) * 0x190) - 0xC8);
        M2C_FIELD(arg0, u8 *, 0x1D3) = (u8) (M2C_FIELD(arg0, u8 *, 0x1D3) | 0x80);
        stageSoundEffect((((M2C_FIELD(arg0, u8 *, 5) & 1) + 1) << 0x10) | 0x04000001, arg0 + 0x38);
        M2C_FIELD(arg0, u8 *, 0x1C0) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C0) | 0x12);
        M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) & ~4);
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x14E) != 0) {
            moveByFacingXZ(arg0, 0);
        }
        M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) + updateMotionSequence(arg0, arg1, arg2, 0x400));
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 4) = 1;
        M2C_FIELD(arg0, u8 *, 0x1D3) = 0U;
        M2C_FIELD(arg0, u8 *, 0x1C0) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C0) & 0xED);
        M2C_FIELD(arg0, u16 *, 0x154) = (u16) (M2C_FIELD(arg0, u16 *, 0x154) | 2);
        return;
    default:
        return;
    }
}
