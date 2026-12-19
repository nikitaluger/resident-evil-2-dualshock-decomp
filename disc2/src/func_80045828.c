/* identical to func_80045850 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB90[];
s32 func_80015FE8(void);
s32 func_8001BF10(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 func_8002959C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_80045828(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp10[3];
    void *temp_s1;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x14C) = 0xF0109;
    }
    if (*(s16 *)((u8 *)arg0 + 0x10C) != 0) {
        temp_s1 = *(void **)((u8 *)arg0 + 0x198);
        sp10[0] = 0;
        sp10[1] = 0xC8;
        sp10[2] = 0;
        if (*(s16 *)((u8 *)arg0 + 0x10C) < (*(s32 *)((u8 *)temp_s1 + 0x7C4) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)arg0 + 0x76), (u8 *)temp_s1 + 0x7AC, sp10);
        }
        temp_s1 = *(void **)((u8 *)arg0 + 0x198);
        if (*(s16 *)((u8 *)arg0 + 0x10C) < (*(s32 *)((u8 *)temp_s1 + 0x9C8) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)arg0 + 0x76), (u8 *)temp_s1 + 0x9B0, sp10);
        }
    }
    if (arg3 & 8) {
        *(s16 *)((u8 *)arg0 + 0x76) = (s16)((u16)*(s16 *)((u8 *)arg0 + 0x76) - 0x40);
    }
    if (arg3 & 2) {
        *(s16 *)((u8 *)arg0 + 0x76) = (s16)((u16)*(s16 *)((u8 *)arg0 + 0x76) + 0x40);
    }
    if (func_8002959C(arg0, arg1, arg2, 0x10100) != 0) {
        s32 *p = D_800CFB90;
        *(s32 *)((u8 *)arg0 + 4) = 1;
        *(u8 *)((u8 *)arg0 + 0x1C0) = (u8)(*(u8 *)((u8 *)arg0 + 0x1C0) & 0xED);
        *p &= ~0x80;
    }
}
