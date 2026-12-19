/* identical to func_80031AC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 Moji_buff[0xC0];
    u32 *pBuff_ptr;
} MOJI;

extern MOJI D_800E83F0;

void func_80031AE0(void) {
    u32 *p;
    s32 i;

    p = D_800E83F0.Moji_buff;
    i = 0xC0;
    do {
        *p = 0;
        i--;
        p++;
    } while (i != 0);
    D_800E83F0.pBuff_ptr = D_800E83F0.Moji_buff;
}
