/* identical to func_80051718 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C3B50;
extern u8 D_800CC1A0[];
extern s32 D_800CFB94;
extern u8 D_800D4201;
extern s32 D_800D4450;
extern u8 D_800E86F4;

void func_8002FE54(s32, s32, s32, s32);
void func_80069714(void);

void func_800516F0(void) {
    s32 temp_v1;
    u8 temp_v0;
    u8 *base = D_800CC1A0;
    u8 *p2;

    if (D_800D4201 == 0) {
        if (!(D_800E86F4 & 0x80)) {
            if (!(D_800E86F4 & 1)) {
                *(s8 *)(base + D_800C3B50 * 4 + 0x8854) = 0;
                *(s8 *)(base + D_800C3B50 * 4 + 0x8856) = 0;
                func_80069714();
            } else {
                *(s8 *)(base + D_800C3B50 * 4 + 0x8855) = 1;
            }
            *(s32 *)(base + 0x82B0) = 0;
        }
    } else {
        temp_v1 = D_800D4201 - 1;
        D_800C3B50 = temp_v1;
        if (!(D_800E86F4 & 0x80)) {
            p2 = base + temp_v1 * 4;
            temp_v0 = *(u8 *)(p2 + 0x8855) - 1;
            *(u8 *)(p2 + 0x8855) = temp_v0;
            if (!(temp_v0 & 0xFF)) {
                func_8002FE54(0, 0x100, 9, 0xFF000000);
                D_800CFB94 |= 0xFF000000;
            } else {
                D_800D4450 = 0;
            }
            *(s8 *)(base + 0x8061) = 0;
        }
    }
}
