/* identical to func_8006668C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_8006637C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011A44;
extern u8 D_800D482C;
s32 func_80066CFC(u8 *arg0, s32 arg1, s32 arg2);
void func_800772C4(s32 arg0, u32 arg1);

void func_80066664(u8 *arg0) {
    struct SV3 sp10;
    u8 temp_v1;

    sp10 = D_80011A44;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 != 1) {
            return;
        }
        goto block_4;
    }
    *(s32 *)(arg0 + 0x14C) = sp10.a + 0x70000;
    arg0[6] = 1;
block_4:
    if (func_80066CFC(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184)) & 0xFF) {
        func_800772C4((s32)&D_800D482C, arg0[0x1CB]);
        arg0[5] = 6;
        arg0[6] = 0;
        if (*(u16 *)(arg0 + 0x1CC) & 4) {
            arg0[5] = 21;
            arg0[6] = 2;
        }
    }
}
