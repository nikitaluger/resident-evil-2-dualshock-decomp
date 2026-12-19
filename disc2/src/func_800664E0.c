/* identical to func_80066508 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011A44;
extern u8 D_800A8BFC[];
extern u8 D_800D482C;
extern s32 D_800D764C;
void func_800772C4(s32 arg0, u32 arg1);
s32 func_8004F474(u8 *arg0, s32 arg1, s32 arg2);
s32 func_80066AD4(u8 *arg0, s32 arg1, s32 arg2);
s32 func_80066BA4(u8 *arg0, s32 arg1, s32 arg2);

void func_800664E0(u8 *arg0) {
    struct SV3 sp10;
    s32 var_v0;
    s32 temp_v1;
    u8 temp_v1_2;

    sp10 = D_80011A44;
    temp_v1 = arg0[6];
    switch (temp_v1) {
    case 1:
        goto block_9;
    case 0:
        temp_v1_2 = arg0[8];
        if (temp_v1_2 < 0x10U) {
            s32 var_v0_a1;
            var_v0_a1 = temp_v1_2 + 0x10;
            *(s16 *)(arg0 + 0x144) = D_800A8BFC[var_v0_a1 * 2];
        } else {
            s32 var_v0_a2;
            var_v0_a2 = temp_v1_2 - 0x40;
            *(s16 *)(arg0 + 0x144) = D_800A8BFC[var_v0_a2 * 2];
        }
        *(s16 *)(arg0 + 0x148) = 0;
        *(s32 *)(arg0 + 0x14C) = sp10.a + 0x70000;
        arg0[6] = 1;
        /* fallthrough */
    block_9:
        if (func_80066AD4(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184)) & 0xFF) { 
            arg0[6] = 2;
        }
        break;
    case 2:
        if ((*(u16 *)(arg0 + 0x112) & 0x10) != 0) {
            if (func_8004F474(arg0, 0x1C2, D_800D764C) != 0) {
                break;
            }
        }
        if (func_80066BA4(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184)) & 0xFF) {
            func_800772C4((s32)&D_800D482C, arg0[0x1CB]);
            arg0[5] = 6;
            arg0[6] = 0;
            if (*(u16 *)(arg0 + 0x1CC) & 4) {
                arg0[5] = 0x12;
                arg0[6] = 2;
            }
        }
        break;
    }
}
