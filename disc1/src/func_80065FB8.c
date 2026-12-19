struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
struct SB3 {
    u8 a;
    u8 b;
    u8 c;
};
extern struct SV3 D_80011A44;
extern struct SB3 D_80011A4C;
extern u8 D_800A8D40[];
extern u8 D_800D4874[];
void setFlagBit(void *arg0, u32 arg1);
void playerClimbCheck(u8 *arg0);
s32 func_80066AFC(u8 *arg0, s32 arg1, s32 arg2);
s32 func_80066BCC(u8 *arg0, s32 arg1, s32 arg2);

void func_80065FB8(u8 *arg0) {
    struct SV3 sp10;
    struct SB3 sp18;
    s32 temp_v1;
    u8 temp_v1_2;

    sp10 = D_80011A44;
    sp18 = D_80011A4C;
    temp_v1 = arg0[6];
    switch (temp_v1) {
    case 1:
        goto block_9;
    case 0:
        temp_v1_2 = arg0[8];
        if (temp_v1_2 < 0x10U) {
            s32 var_v0_a1;
            var_v0_a1 = temp_v1_2 + 0x10;
            *(s16 *)(arg0 + 0x144) = D_800A8D40[var_v0_a1 * 2];
        } else {
            s32 var_v0_a2;
            var_v0_a2 = temp_v1_2 - 0x40;
            *(s16 *)(arg0 + 0x144) = D_800A8D40[var_v0_a2 * 2];
        }
        *(s16 *)(arg0 + 0x148) = 0;
        *(s32 *)(arg0 + 0x14C) = sp10.a + 0x70000;
        arg0[6] = 1;
    block_9:
        if (func_80066AFC(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184)) & 0xFF) {
            *(s32 *)(arg0 + 0x14C) = sp18.a + 0x70000;
            arg0[6] = 2;
        }
        break;
    case 2:
        playerClimbCheck(arg0);
        if (func_80066BCC(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184)) & 0xFF) {
            setFlagBit(D_800D4874, arg0[0x1CB]);
            arg0[5] = 6;
            arg0[6] = 0;
            if (*(u16 *)(arg0 + 0x1CC) & 4) {
                arg0[5] = 5;
                arg0[6] = 2;
            }
        }
        break;
    }
}
