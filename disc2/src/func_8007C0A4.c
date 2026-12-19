/* identical to func_8007C0EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800EA208[];
s32 func_8007C5F0(s32 arg0, s16 arg1);
extern void (*D_800CBC08)(s16, s16, u8);
extern void (*D_800CBC0C)(s16, s16, u8);
extern void (*D_800CBC10)(s16, s16, u8);
extern void (*D_800CBC14)(s16, s16, u8);
extern void (*D_800CBC18)(s16, s16, u8);
extern void (*D_800CBC1C)(s16, s16, u8);
extern void (*D_800CBC20)(s16, s16, u8);
extern void (*D_800CBC24)(s16, s16, u8);
extern void (*D_800CBC28)(s16, s16, u8);
extern void (*D_800CBC2C)(s16, s16, u8);
extern void (*D_800CBC30)(s16, s16, s32);

void func_8007C0A4(s16 arg0, s16 arg1, s32 arg2) {
    s32 temp_a2;
    u8 *temp_v1;
    u8 temp_v1_2;
    u8 *temp_s0;
    s16 a0s;
    s16 a1s;

    a0s = arg0;
    a1s = arg1;
    temp_s0 = (u8 *)D_800EA208[a0s] + a1s * 0xB0;
    temp_v1 = *(u8 **)temp_s0;
    temp_a2 = arg2 & 0xFF;
    *(u8 **)temp_s0 = temp_v1 + 1;
    temp_v1_2 = *temp_v1;

    switch (temp_a2) {
    case 0x0:
        *(temp_s0 + 0x26) = temp_v1_2;
        *(s32 *)(temp_s0 + 0x90) = func_8007C5F0(a0s, a1s);
        return;
    case 0x6:
        D_800CBC08(a0s, a1s, temp_v1_2);
        return;
    case 0x7:
        D_800CBC0C(a0s, a1s, temp_v1_2);
        return;
    case 0xA:
        D_800CBC10(a0s, a1s, temp_v1_2);
        return;
    case 0xB:
        D_800CBC14(a0s, a1s, temp_v1_2);
        return;
    case 0x40:
        D_800CBC18(a0s, a1s, temp_v1_2);
        return;
    case 0x5B:
        D_800CBC2C(a0s, a1s, temp_v1_2);
        return;
    case 0x62:
        D_800CBC1C(a0s, a1s, temp_v1_2);
        return;
    case 0x63:
        D_800CBC20(a0s, a1s, temp_v1_2);
        return;
    case 0x64:
        D_800CBC24(a0s, a1s, temp_v1_2);
        return;
    case 0x65:
        D_800CBC28(a0s, a1s, temp_v1_2);
        return;
    case 0x79:
        ((void (*)(s16, s16))D_800CBC30)(a0s, a1s);
        return;
    default:
        *(s32 *)(temp_s0 + 0x90) = func_8007C5F0((s16)arg0, (s16)arg1);
        return;
    }
}
