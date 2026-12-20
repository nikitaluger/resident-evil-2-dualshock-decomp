typedef struct {
    u32 Moji_buff[0xC0];
    u32 *pBuff_ptr;
} MOJI;

extern MOJI D_800E8438;

void clearMojiBuffer(void) {
    u32 *p;
    s32 i;

    p = D_800E8438.Moji_buff;
    i = 0xC0;
    do {
        *p = 0;
        i--;
        p++;
    } while (i != 0);
    D_800E8438.pBuff_ptr = D_800E8438.Moji_buff;
}
