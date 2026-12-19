/* identical to func_8003F778 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK func_800152C8(void *, M2C_UNK);
s32 func_8002959C(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8005BA00(s32, void *);

void func_8003F794(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 6);
    switch (temp_v1) {
    case 0:
        M2C_FIELD(arg0, u8 *, 6) = 1U;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
        M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((M2C_FIELD(arg0, u8 *, 5) & 1) + 0x30003);
        M2C_FIELD(arg0, s32 *, 0x144) = (s32) (((M2C_FIELD(arg0, u8 *, 5) & 1) * 0x190) - 0xC8);
        M2C_FIELD(arg0, u8 *, 0x1D3) = (u8) (M2C_FIELD(arg0, u8 *, 0x1D3) | 0x80);
        func_8005BA00((((M2C_FIELD(arg0, u8 *, 5) & 1) + 1) << 0x10) | 0x04000001, arg0 + 0x38);
        M2C_FIELD(arg0, u8 *, 0x1C0) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C0) | 0x12);
        M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) & ~4);
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x14E) != 0) {
            func_800152C8(arg0, 0);
        }
        M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) + func_8002959C(arg0, arg1, arg2, 0x400));
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 4) = 1;
        M2C_FIELD(arg0, u8 *, 0x1D3) = 0U;
        M2C_FIELD(arg0, u8 *, 0x1C0) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C0) & 0xED);
        M2C_FIELD(arg0, u16 *, 0x154) = (u16) (M2C_FIELD(arg0, u16 *, 0x154) | 2);
        return;
    default:
        return;
    }
}
