/* identical to func_8007B19C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C[9];
    s8 unk_15;
    u8 unk_16[5];
    s8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20[0x70];
    s32 unk_90;
} S_8007B19C;

extern s32 *D_800EA208[];
s32 func_8007C5F0(s32, s16);

void func_8007B154(s16 arg0, s16 arg1, u8 arg2) {
    S_8007B19C *temp_s0;
    u8 temp_v1_2;
    u32 temp_v0;

    temp_s0 = (S_8007B19C *)((u8 *)D_800EA208[arg0] + (arg1 * 0xB0));
    switch (arg2) {
        case 0x14:
            temp_s0->unk_1B = arg2;
            temp_s0->unk_1C = 1;
            temp_s0->unk_90 = func_8007C5F0(arg0, arg1);
            temp_s0->unk_08 = temp_s0->unk_00;
            return;
        case 0x1E:
            temp_v1_2 = temp_s0->unk_1D;
            temp_v0 = temp_v1_2 & 0xFF;
            temp_s0->unk_1B = arg2;
            if (temp_v0 == 0) {
                temp_s0->unk_15 = 0;
                temp_s0->unk_90 = func_8007C5F0(arg0, arg1);
                return;
            }
            if (temp_v0 < 0x7FU) {
                temp_s0->unk_1D = temp_v1_2 - 1;
                temp_s0->unk_90 = func_8007C5F0(arg0, arg1);
                if (temp_s0->unk_1D != 0) {
                    temp_s0->unk_00 = temp_s0->unk_08;
                    return;
                }
                temp_s0->unk_15 = 0;
                return;
            }
            func_8007C5F0(arg0, arg1);
            temp_s0->unk_90 = 0;
            temp_s0->unk_00 = temp_s0->unk_08;
            return;
        default:
            temp_s0->unk_1B = arg2;
            temp_s0->unk_1F = temp_s0->unk_1F + 1;
            temp_s0->unk_90 = func_8007C5F0(arg0, arg1);
            return;
    }
}
