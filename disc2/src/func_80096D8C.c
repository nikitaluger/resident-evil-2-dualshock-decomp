/* identical to func_80096DD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct S_80096DD4_3C {
    u8 pad_0[3];
    u8 f_3;
    u8 f_4;
    u8 f_5;
    u8 f_6;
} S_80096DD4_3C;

typedef struct S_80096DD4 {
    u8 pad_0[0x3C];
    S_80096DD4_3C * volatile f_3C;
    u8 pad_40[6];
    u8 f_46;
    u8 f_47;
    u8 pad_48[1];
    s8 f_49;
    u8 pad_4A[0xE3 - 0x4A];
    u8 f_E3;
    u8 f_E4;
    u8 pad_E5[1];
    s16 f_E6;
    u8 f_E8;
    u8 f_E9;
    u8 f_EA;
    u8 pad_EB[1];
    s32 f_EC;
} S_80096DD4;

s32 func_80096ED8(S_80096DD4 *arg0);
void func_80096F10(S_80096DD4 *arg0, S_80096DD4 *arg1);

s32 func_80096D8C(S_80096DD4 *arg0) {
    u8 temp_v0;
    u8 state;
    S_80096DD4_3C *temp_v0_2;

    state = arg0->f_46;
    switch (state) {
    case 2:
        arg0->f_E3 = arg0->f_3C->f_3;
        arg0->f_E4 = arg0->f_3C->f_4;
        arg0->f_E6 = 0;
        arg0->f_E9 = arg0->f_3C->f_5;
        arg0->f_EA = arg0->f_3C->f_6;
        arg0->f_EC = 0;
        break;
    case 3:
        temp_v0_2 = arg0->f_3C;
        {
            s32 b4 = temp_v0_2->f_4;
            s32 b5 = temp_v0_2->f_5;
            arg0->f_47 = 0;
            arg0->f_E6 = (s16)(b5 + (b4 << 8));
        }
        break;
    case 4:
        arg0->f_EC += 8 + ((arg0->f_3C->f_4 + 3) & 0x1FC);
        temp_v0 = arg0->f_47 + 1;
        arg0->f_47 = temp_v0;
        if ((u32) (temp_v0 & 0xFF) < (u8) arg0->f_EA) {
            return 0;
        }
        if (func_80096ED8(arg0) >= 0x81) {
            arg0->f_46 = 0xFEU;
            arg0->f_49 = 2;
        } else {
            arg0->f_46 = 0xFFU;
            func_80096F10(arg0, (S_80096DD4 *)((u8 *)arg0 + 0x63));
            arg0->f_46 = 2U;
        }
        return 0;
    default:
        break;
    }
    return 1;
}
