/* identical to func_80031AC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 Moji_buff[0xC0];
    u32 *pBuff_ptr;
} MOJI;

extern MOJI gMojiWork;

/**
 * Clears the moji text work buffer (0xC0 words) and resets the buffer write pointer to the start of
 * the buffer.
 */
void clearMojiBuffer(void) {
    u32 *ptr;
    s32 remaining;

    ptr = gMojiWork.Moji_buff;
    remaining = 0xC0;
    do {
        *ptr = 0;
        remaining--;
        ptr++;
    } while (remaining != 0);
    gMojiWork.pBuff_ptr = gMojiWork.Moji_buff;
}
