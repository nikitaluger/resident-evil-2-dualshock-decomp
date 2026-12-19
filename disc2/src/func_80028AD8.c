/* identical to func_80028AD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015FE8(s16);
s32 func_8001BF10(s32, s32, void *, s32);
s32 func_80028F48(void *, void *, void *, s32);
s32 func_8004C194(void *, s32, s32, s32);
s32 func_8004FB78(void *, s32, s32, s32);
void func_8008DB5C(void *, u16 *, void *);
void func_8008E1AC(u16 *, void *);
extern u32 *D_800CE2E8;

void func_80028AD8(void *arg0, void *arg1) {
    u8 sp10[0x20];
    u16 sp30[3];
    u8 sp38[0x60];
    s16 temp_a0;
    s32 temp_v0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a0_2;
    u32 *temp_s3;

    temp_s3 = D_800CE2E8;
    if (*(s16 *)((s8 *)arg0 + 0x86) == 0) {
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x38);
        sp30[2] = 0;
        sp30[0] = 0;
        func_8008E1AC(sp30, sp10);
        sp30[0] = *(u16 *)((s8 *)arg0 + 0x3C);
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x3A);
        func_8008DB5C(sp10, sp30, (s8 *)arg0 + 0x38);
        *(s16 *)((s8 *)arg0 + 0x86) = 3;
        *(s8 *)((s8 *)arg0 + 0x7A) = 0xF;
    }
    if (*(s16 *)((s8 *)arg0 + 0x86) >= 2) {
        temp_v0 = func_8004FB78((s8 *)arg0 + 0x5C, 0x64, 0x2000, 1);
        *(s32 *)((s8 *)arg1 + 0x14) = *(s32 *)((s8 *)arg1 + 0x14) + (s16) *(u16 *)((s8 *)arg0 + 0x38);
        temp_v1 = *(u16 *)((s8 *)arg0 + 0x3A) + (s8) *(u8 *)((s8 *)arg0 + 0x79);
        *(u16 *)((s8 *)arg0 + 0x3A) = temp_v1;
        *(s32 *)((s8 *)arg1 + 0x18) = *(s32 *)((s8 *)arg1 + 0x18) + (s16) temp_v1;
        temp_a0 = (s16) *(u16 *)((s8 *)arg0 + 0x3C);
        *(s32 *)((s8 *)arg1 + 0x1C) = *(s32 *)((s8 *)arg1 + 0x1C) + temp_a0;
        if (temp_v0 < *(s32 *)((s8 *)arg1 + 0x18)) {
            *(s16 *)((s8 *)arg0 + 0x86) = (s16) ((u16) *(s16 *)((s8 *)arg0 + 0x86) - 1);
            *(s32 *)((s8 *)arg1 + 0x18) = temp_v0;
            *(u16 *)((s8 *)arg0 + 0x3A) = (u16) (((-(s32)(s16) *(u16 *)((s8 *)arg0 + 0x3A)) << 16) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x3C) << 0x10) >> 0x12);
            func_8001BF10(((((u32) *temp_s3 >> 0x13) & 0x18) << 0x10) | 0x7D0, func_80015FE8(temp_a0) * 0x10, (s8 *)arg0 + 0x48, 0);
            temp_v1_2 = *(s32 *)((s8 *)arg0 + 0);
            if (temp_v1_2 & 0x10) {
                *(s32 *)((s8 *)arg0 + 0) = temp_v1_2 | 0x2000;
                *(s16 *)((s8 *)arg0 + 0x8C) = 0x1B58;
                *(s16 *)((s8 *)arg0 + 0x90) = 0x1B58;
                *(s16 *)((s8 *)arg0 + 0x8E) = 0;
                *(s16 *)((s8 *)arg0 + 0x86) = 1;
            }
            if (*(s16 *)((s8 *)arg0 + 0x86) == 1) {
                *(s32 *)((s8 *)arg1 + 0x18) = temp_v0;
                *(s32 *)((s8 *)arg0 + 0) = *(s32 *)((s8 *)arg0 + 0) & ~1;
            }
        }
        if (func_8004C194((s8 *)arg0 + 0x5C, 0x64, 1 << (*(s32 *)((s8 *)arg0 + 0x60) / -1800), 0x2000) != 0) {
            s32 tneg;
            s32 tneg2;
            *(u16 *)((s8 *)arg0 + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x3C) << 0x10) >> 0x12);
            *(s16 *)((s8 *)arg0 + 0x38) = (tneg = -*(s16 *)((s8 *)arg0 + 0x38));
            *(s16 *)((s8 *)arg0 + 0x3C) = (tneg2 = -*(s16 *)((s8 *)arg0 + 0x3C));
        }
    }
    if (*(s8 *)((s8 *)arg0 + 0x7A) >= 0) {
        sp30[0] = *(u16 *)((s8 *)arg0 + 0x3E);
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x40);
        sp30[2] = *(u16 *)((s8 *)arg0 + 0x42);
        func_8008E1AC(sp30, sp38);
        temp_a0_2 = (s8 *)arg0 + 0x48;
        func_80028F48(temp_a0_2, sp38, temp_a0_2, 0x1000 - (*(s8 *)((s8 *)arg0 + 0x7A) << 8));
        *(s8 *)((s8 *)arg0 + 0x7A) = (s8) ((u8) *(s8 *)((s8 *)arg0 + 0x7A) - 1);
    }
}
