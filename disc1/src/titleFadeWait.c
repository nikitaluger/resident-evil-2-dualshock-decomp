s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C2B0(s32, s32, s32, s32);
u32 func_8002C350(s32);
s32 stageSoundEffect(s32, s32);
extern u8 gTitleWork[];
extern u8 gTitleFadePhase;

/**
 * Title-screen fade state machine driven by gTitleFadePhase. With start == 0 it begins or advances the
 * current fade step (sound cue plus fade-entry setup), otherwise it only polls the step. Returns 1
 * once the fade counter signals the final step has been reached and the closing fade was applied, 0
 * while it is still running.
 */
s32 titleFadeWait(s32 start) {
    s32 var_a1;
    u8 *titleWork = (u8 *)&gTitleWork;

    if (start == 0) {
        switch (gTitleFadePhase) {
        case 0:
            stageSoundEffect(0x04000000, 0);
            func_8002C1A0(0x100, -0x800, 7, 1);
            gTitleFadePhase++;
            /* fallthrough */
        case 1:
            if (func_8002C350(0) != 0) {
                titleWork[0x42]++;
            }
            return 0;
        case 2:
            func_8002C1A0(0x200, 0x80, 7, 1);
            func_8002C2B0(0, 0x1000, 0x101010, 0);
            gTitleFadePhase++;
            goto block_17;
        case 3:
            goto block_17;
        default:
            return 0;
        }
    }
    if (gTitleFadePhase != 0) {
        if (gTitleFadePhase != 1) {
            return 0;
        }
        goto block_17;
    }
    func_8002C1A0(0x200, 0x1800, 7, 1);
    func_8002C2B0(0, 0x200, 0x101010, 0);
    gTitleFadePhase++;
block_17:
    if (func_8002C350(0) == 0) {
        return 0;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    return 1;
}
