typedef struct {
    u32 Moji_buff[0xC0];
    u32 *pBuff_ptr;
} MOJI;

extern MOJI gMojiWork;

/**
 * Clears the whole moji character buffer (0xC0 words) and resets its write pointer to the start, so
 * the next text starts from an empty buffer.
 */
void clearMojiBuffer(void) {
    u32 *buff;
    s32 remaining;

    buff = gMojiWork.Moji_buff;
    remaining = 0xC0;
    do {
        *buff = 0;
        remaining--;
        buff++;
    } while (remaining != 0);
    gMojiWork.pBuff_ptr = gMojiWork.Moji_buff;
}
