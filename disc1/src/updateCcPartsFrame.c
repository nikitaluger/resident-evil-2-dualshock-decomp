typedef struct {
    u8 Cc_ctr;
    u8 Cc_cnt;
    u8 Cc_wait;
    u8 Cc_num;
} CC_ANIM;

/**
 * Advances the frame counter of one Cc parts entry according to `mode` and
 * writes the resulting texture frame index (<< 4) to `pFrame`. Modes 1-4 walk
 * the counter forward/backward over Cc_num * Cc_wait sub-frames; modes 3 and 4
 * ping-pong by rewriting Cc_ctr to 0x84 / 0x83 when they hit an end.
 */
void updateCcPartsFrame(CC_ANIM *pAnim, u16 *pFrame, u32 mode) {
    switch (mode) {
        case 0:
            *pFrame = pAnim->Cc_num << 4;
            break;
        case 1:
            *pFrame = (pAnim->Cc_cnt / pAnim->Cc_wait) << 4;
            if (pAnim->Cc_cnt != pAnim->Cc_num * pAnim->Cc_wait - 1) {
                pAnim->Cc_cnt++;
            }
            break;
        case 2:
            *pFrame = (pAnim->Cc_cnt / pAnim->Cc_wait) << 4;
            if (++pAnim->Cc_cnt == pAnim->Cc_num * pAnim->Cc_wait) {
                pAnim->Cc_cnt = 0;
            }
            break;
        case 3:
            *pFrame = (pAnim->Cc_cnt / pAnim->Cc_wait) << 4;
            if (++pAnim->Cc_cnt == pAnim->Cc_num * pAnim->Cc_wait) {
                pAnim->Cc_cnt -= pAnim->Cc_wait;
                pAnim->Cc_ctr = 0x84;
            }
            break;
        case 4:
            pAnim->Cc_cnt--;
            *pFrame = (pAnim->Cc_cnt / pAnim->Cc_wait) << 4;
            if (pAnim->Cc_cnt == 0) {
                pAnim->Cc_cnt += pAnim->Cc_wait;
                pAnim->Cc_ctr = 0x83;
            }
            break;
    }
}
