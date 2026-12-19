/* identical to func_80084778 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D7804;
extern u8 D_800DCBE8[];

s32 func_80084730(s8 *arg0, s8 *arg1) {
    u8 count;
    u8 i;
    u8 *entry;
    u8 key;

    count = 0;
    i = 0;
    if (D_800DCBE8[0] != 0) {
        do {
            entry = (u8 *)((((D_800DCBE8[7] << 4) + i) << 5) + D_800D7804);
            key = D_800DCBE8[2];
            if (entry[6] <= key && entry[7] >= key) {
                arg1[count] = *(u16 *)(entry + 0x16);
                arg0[count++] = i;
            }
            i++;
        } while (i < D_800DCBE8[0]);
    }
    return count;
}
