/* identical to func_800459E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

M2C_UNK func_8001BF10(M2C_UNK, s16, s32, s16 *);    /* extern */
s32 func_8002959C(void *, s32, s32, s32);                 /* extern */
M2C_UNK func_80042448(void *);                      /* extern */
M2C_UNK func_8005BA00(s32, void *);                 /* extern */
M2C_UNK func_8006A2B4();                            /* extern */

void func_800459BC(void *arg0, s32 arg1, s32 arg2) {
    s16 sp10[4];
    s8 *temp_parts;
    s32 temp_v1;

    if (M2C_FIELD(arg0, u8 *, 7) == 0) {
        M2C_FIELD(arg0, u8 *, 7) = 1U;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x70010;
    }
    if (func_8002959C(arg0, arg1, arg2, 0x200) != 0) {
        M2C_FIELD(arg0, s16 *, 6) = 1;
    }
    temp_v1 = *M2C_FIELD(arg0, s32 **, 0x178);
    if (temp_v1 & 0x100000) {
        func_8005BA00((temp_v1 & 0xF0000) | 0x01000001, arg0 + 0x38);
    }
    if ((*M2C_FIELD(arg0, s32 **, 0x178) & 0x200000) && (M2C_FIELD(arg0, u16 *, 0x154) & 1)) {
        if ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) == 0xD) {
            temp_parts = (s8 *) M2C_FIELD(arg0, s32 *, 0x198);
            sp10[0] = 0x64;
            sp10[1] = 0xDC;
            sp10[2] = 0;
            func_8001BF10(0x02070800, M2C_FIELD(arg0, s16 *, 0x76), (s32) (temp_parts + 0x7AC), sp10);
        } else {
            func_80042448(arg0);
        }
        M2C_FIELD(arg0, u16 *, 0x154) = (u16) (M2C_FIELD(arg0, u16 *, 0x154) & 0xFFFE);
    }
    if (*M2C_FIELD(arg0, s32 **, 0x178) & 0x400000) {
        func_8006A2B4();
        M2C_FIELD(arg0, u16 *, 0x154) = (u16) (M2C_FIELD(arg0, u16 *, 0x154) | 1);
    }
}




