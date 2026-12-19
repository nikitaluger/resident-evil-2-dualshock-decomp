/* identical to func_80062A28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void *memcpy(void *dst, void *src, u32 n);
extern u8 D_80011980[];
extern u8 D_800A68EC[];
extern u8 D_800A6F48[];
extern u8 D_800D8CC3[];

void func_80041070(void *arg0, void *arg1);
s32 func_8001BF10(s32 arg0, s32 arg1, void *arg2, void *arg3);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 func_800410A4(void *arg0, s32 arg1, void *arg2);
void func_80042340(void *arg0, s32 arg1, s16 arg2);
void func_80042A84(void *arg0);

void func_80062A00(void *arg0, s32 arg1, s32 arg2) {
    s16 sp10[8];
    s16 sp20[3];
    s16 temp_v1;
    s32 temp_v0;
    u32 temp_a1;
    u8 temp_s0;
    void *temp_s0_2;

    typedef struct { s16 f[5]; } S10;
    *(S10 *)sp10 = *(S10 *)D_80011980;
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        temp_s0 = *(u8 *)((u8 *)arg0 + 8);
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x14C) = (s32)(sp10[(u16)*(u16 *)((u8 *)arg0 + 0x154) >> 0xD] + 0x70000);
        *(u8 *)((u8 *)arg0 + 8) = 1;
        func_80042340(arg0, *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x198) + 0x9C8), 3);
        *(u8 *)((u8 *)arg0 + 8) = temp_s0;
        func_80041070(arg0, (u8 *)D_800A68EC + (D_800A6F48[(u32)*(u32 *)((u8 *)arg0 + 0) >> 0x1D] * 8));
        *(u16 *)((u8 *)arg0 + 0x21C) &= 0xBFFF;
        temp_v1 = *(s16 *)((u8 *)arg0 + 0x10C);
        if (temp_v1 != 0) {
            if (temp_v1 < *(s16 *)((u8 *)arg0 + 0x1C2)) {
                func_80042A84(arg0);
            }
        }
        temp_s0_2 = (u8 *)*(void **)((u8 *)arg0 + 0x198) + 0x7AC;
        sp20[0] = 0x8A;
        sp20[1] = 0x267;
        sp20[2] = 8;
        func_8001BF10(0x030A0E00, 0, temp_s0_2, &sp20);
        *(D_800D8CC3 + ((func_8001BF10(0x01000E00, 0, temp_s0_2, &sp20) & 0xFF) * 0x7C)) = 1;
    }
    temp_a1 = (u32)*(u32 *)((u8 *)arg0 + 0) >> 0x1D;
    temp_v0 = func_800410A4(arg0, temp_a1 | 0x20000, (u8 *)D_800A68EC + (D_800A6F48[temp_a1] * 8));
    if (temp_v0 != 0) {
        if (temp_v0 != 0xFF) {
            *(u16 *)((u8 *)arg0 + 0x21C) |= 0x4000;
        }
    }
    if (func_8002959C((u8 *)arg0, (u32)arg1, (u32)arg2, 0x200) != 0) {
        *(s16 *)((u8 *)arg0 + 6) = 1;
    }
}
