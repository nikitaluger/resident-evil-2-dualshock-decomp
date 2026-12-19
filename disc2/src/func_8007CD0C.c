/* identical to func_8007CD54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80084064();
extern char D_800EA208[];

void func_8007CD0C(s32 arg0, s16 arg1, s32 arg2, s8 arg3) {
    s32 temp_off;
    char *temp_addr;
    s32 *temp_t2;
    s32 temp_a2;
    s32 temp_t1;
    void *temp_t0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_off = arg0 << 0x10;
    temp_addr = D_800EA208;
    temp_t2 = (s32 *)((temp_off >> 0xE) + temp_addr);
    temp_t1 = arg1 * 0xB0;
    temp_t0 = (void *)(*temp_t2 + temp_t1);
    *(s32 *)temp_t0 = *(s32 *)((s8 *)temp_t0 + 4);
    *(s32 *)((s8 *)temp_t0 + 8) = *(s32 *)((s8 *)temp_t0 + 4);
    *(s32 *)((s8 *)temp_t0 + 0xC) = *(s32 *)((s8 *)temp_t0 + 4);
    temp_v1 = (void *)(temp_t1 + *temp_t2);
    *(s32 *)((s8 *)temp_v1 + 0x98) &= ~0x200;
    temp_a2 = arg2 & 0xFF;
    temp_v1_2 = (void *)(temp_t1 + *temp_t2);
    *(s32 *)((s8 *)temp_v1_2 + 0x98) &= ~4;
    *(s8 *)((s8 *)temp_t0 + 0x20) = arg3;
    if (temp_a2 == 1) {
        temp_v1_3 = (void *)(temp_t1 + *temp_t2);
        *(s32 *)((s8 *)temp_v1_3 + 0x98) |= 1;
        *(s8 *)((s8 *)temp_t0 + 0x21) = 0;
        *(s8 *)((s8 *)temp_t0 + 0x14) = 1;
        func_80084064((s16) (arg0 | (arg1 << 8)), *(u16 *)((s8 *)temp_t0 + 0x58), *(u16 *)((s8 *)temp_t0 + 0x5A), 1);
        return;
    }
    if (temp_a2 == 0) {
        temp_v1_4 = (void *)(arg1 * 0xB0 + *temp_t2);
        *(s32 *)((s8 *)temp_v1_4 + 0x98) |= 2;
    }
}
