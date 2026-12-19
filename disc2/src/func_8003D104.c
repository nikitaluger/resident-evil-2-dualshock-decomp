/* identical to func_8003D0E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern signed char D_80010EE4[];
s32 func_800152C8();
s32 func_80015E7C();
s32 func_80015FE8();
s32 func_8001BF10();
s32 func_8002959C();
s32 func_8005C018();
extern s32 D_800CFB90[];
typedef struct { s8 a; s8 b; s8 c; } Rot3;
typedef struct { u8 pad[0x1E]; u16 f; } SCf;

void func_8003D104(void *arg0) {
    Rot3 sp10;
    s16 sp18[3];
    s32 temp_v1_2;
    s32 temp_v1_2_b1;
    u16 temp_cf;
    u8 temp_v1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;

    sp10 = *(Rot3 *)D_80010EE4;
    temp_v1 = M2C_FIELD(arg0, u8 *, 6);
    if (temp_v1 != 0) {
        if (temp_v1 != 1) {

        } else {
            goto block_4;
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((u8) ((s8 *)&sp10)[M2C_FIELD(arg0, s8 *, 0x151)] + 0x70000);
        M2C_FIELD(arg0, u8 *, 6) = 1U;
        temp_v1_2 = D_800CFB90[0];
        temp_v1_2 &= ~0x80;
        temp_cf = ((SCf *)D_800CFB90)->f;
        temp_v1_2 &= ~0x40;
        D_800CFB90[0] = temp_v1_2;
        D_800CFBAE[0] = temp_cf | 4;
block_4:
        func_80015E7C(arg0, M2C_FIELD(arg0, s32 *, 0x180), M2C_FIELD(arg0, s32 *, 0x184), 0);
        func_8002959C(arg0, M2C_FIELD(arg0, s32 *, 0x180), M2C_FIELD(arg0, s32 *, 0x184), 0x200);
        temp_v1_2_b1 = *M2C_FIELD(arg0, s32 **, 0x178);
        if (temp_v1_2_b1 & 0x4000) {
            func_8005C018(1, (((u32) (temp_v1_2_b1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            D_800CFBAE[0] |= 4;
        }
        if ((M2C_FIELD(arg0, s16 *, 0x10C) != 0) && (M2C_FIELD(arg0, u8 *, 0x14D) & 1)) {
            temp_s0 = M2C_FIELD(arg0, s32 **, 0x198);
            sp18[0] = 0;
            sp18[1] = 0x12C;
            sp18[2] = 0;
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(temp_s0, s32 *, 0x7C4) + 0x12C)) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), temp_s0 + 0x7AC, sp18);
            }
            temp_s0_2 = M2C_FIELD(arg0, s32 **, 0x198);
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(temp_s0_2, s32 *, 0x9C8) + 0x12C)) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), temp_s0_2 + 0x9B0, sp18);
            }
        }
        if ((M2C_FIELD(arg0, u8 *, 8) == 0xD) && ((M2C_FIELD(arg0, u8 *, 0x14D) & 7) == 7)) {
            temp_s1 = M2C_FIELD(arg0, s32 **, 0x198);
            sp18[0] = 0x100 - (func_80015FE8() * 2);
            sp18[1] = -0x2E8 - (func_80015FE8() * 2);
            sp18[2] = 0x100 - (func_80015FE8() * 2);
            {
                s32 tmp = (func_80015FE8() * 2) - 0x900;
                func_8001BF10(0x01262000, M2C_FIELD(arg0, s16 *, 0x76) - tmp, temp_s1 + 0x48, sp18);
            }
        }
    }
    if (M2C_FIELD(arg0, s8 *, 0x151) < 2) {
        M2C_FIELD(arg0, u16 *, 0x144) -= 0x11;
    }
    if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(arg0, s16 *, 0x1C2) - 0x1F4)) {
        M2C_FIELD(arg0, u16 *, 0x144) -= (s16) M2C_FIELD(arg0, u16 *, 0x144) / 3;
    }
    func_800152C8(arg0, 0);
}
