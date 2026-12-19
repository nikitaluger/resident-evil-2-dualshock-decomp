extern s32 gSvVagAtr;
extern u8 gSvCurrent[];

s32 func_80084778(s8 *arg0, s8 *arg1) {
    u8 count;
    u8 i;
    u8 *entry;
    u8 key;

    count = 0;
    i = 0;
    if (gSvCurrent[0] != 0) {
        do {
            entry = (u8 *)((((gSvCurrent[7] << 4) + i) << 5) + gSvVagAtr);
            key = gSvCurrent[2];
            if (entry[6] <= key && entry[7] >= key) {
                arg1[count] = *(u16 *)(entry + 0x16);
                arg0[count++] = i;
            }
            i++;
        } while (i < gSvCurrent[0]);
    }
    return count;
}
