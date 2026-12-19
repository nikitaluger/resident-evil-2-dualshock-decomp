/* identical to func_80028EA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800CE2E8;

void func_80028EA4(void *arg0) {
    u16 temp_v1;

    temp_v1 = *(u16 *)((u8 *)arg0 + 0x9E);
    if (temp_v1 & 0x7FFF) {
        *(u16 *)((u8 *)arg0 + 0x9E) = temp_v1 - 1;
        *(u16 *)((u8 *)arg0 + 0x98) += (s8)*(u8 *)((u8 *)arg0 + 0x9C);
        *(u16 *)((u8 *)arg0 + 0x9A) += (s8)*(u8 *)((u8 *)arg0 + 0x9D);
        if (*(u16 *)((u8 *)arg0 + 0x9E) == 0x8000) {
            *(s16 *)((u8 *)arg0 + 0x38) = 0;
            *(s16 *)((u8 *)arg0 + 0x86) = 0;
            *(s16 *)((u8 *)arg0 + 0x3C) = 0;
            *(s16 *)((u8 *)arg0 + 0x3A) = 0;
            *(s8 *)((u8 *)arg0 + 0x79) = 0x1E;
            *(s16 *)((u8 *)arg0 + 0x3E) = 0;
            *(s32 *)arg0 |= 0x1062;
            *(u16 *)((u8 *)arg0 + 0x40) = *(u16 *)((u8 *)D_800CE2E8 + 0x76);
            *(s16 *)((u8 *)arg0 + 0x42) = 0x400;
        }
    }
}
