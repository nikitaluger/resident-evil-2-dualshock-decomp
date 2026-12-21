/* Animation state of one CC part (the first bytes of CC_PARTS_WORK). */
typedef struct {
    u8 ctrl;   /* 0x00: driver bits; 0x80 = this frame driver, 0x84/0x83 = finished */
    u8 cnt;    /* 0x01: current frame */
    u8 wait;   /* 0x02: frames per animation step */
    u8 num;    /* 0x03: steps per animation cycle */
} CcPartsAnim;

/**
 * Steps a CC part's frame counter and writes the tile X offset it selects
 * ((cnt / wait) << 4).  Mode 0 resets the offset from the step count, modes 1-3
 * advance with clamp, wrap, or wrap-and-finish, and mode 4 steps backwards and
 * finishes.  The ctrl byte selects which driver runs on the next frame.
 */
void updateCcFrameCounter(CcPartsAnim *anim, u16 *tileX, u32 mode) {
    switch (mode) {
        case 0:
            *tileX = anim->num << 4;
            break;
        case 1:
            *tileX = (anim->cnt / anim->wait) << 4;
            if (anim->cnt != anim->num * anim->wait - 1) {
                anim->cnt++;
            }
            break;
        case 2:
            *tileX = (anim->cnt / anim->wait) << 4;
            if (++anim->cnt == anim->num * anim->wait) {
                anim->cnt = 0;
            }
            break;
        case 3:
            *tileX = (anim->cnt / anim->wait) << 4;
            if (++anim->cnt == anim->num * anim->wait) {
                anim->cnt -= anim->wait;
                anim->ctrl = 0x84;
            }
            break;
        case 4:
            anim->cnt--;
            *tileX = (anim->cnt / anim->wait) << 4;
            if (anim->cnt == 0) {
                anim->cnt += anim->wait;
                anim->ctrl = 0x83;
            }
            break;
    }
}
