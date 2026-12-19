/* identical to func_80022EBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015FE8();
M2C_UNK func_8001CBE8(s32 arg0, s16 arg1, s32 arg2, void *arg3);
extern void *D_800DCB88;

void func_80022EBC(void) {
    u8 type;
    u32 code1_1;
    u32 code1_2;
    u32 code1_3;
    u8 *self;
    s16 dir;

    type = M2C_FIELD(D_800DCB88, u8 *, 0x1E) & 0xF8;
    if (M2C_FIELD(D_800DCB88, u8 *, 2) != 0) {
        if (M2C_FIELD(D_800DCB88, u8 *, 2) != 1) {
            return;
        }
    } else {
        M2C_FIELD(D_800DCB88, u16 *, 0x18) = 0x8002;
        M2C_FIELD(D_800DCB88, u8 *, 2) = 1;
        M2C_FIELD(D_800DCB88, u8 *, 3) = 0x5A;
    }
    if (M2C_FIELD(D_800DCB88, u8 *, 3) != 0) {
        code1_1 = 0x26000000 | ((func_80015FE8() % 3 + type) << 16) | (M2C_FIELD(D_800DCB88, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(D_800DCB88, s16 *, 0x22) + (func_80015FE8() % 30) * 400);
        func_8001CBE8(code1_1, dir, M2C_FIELD(D_800DCB88, s32 *, 0x6C), (u8 *)D_800DCB88 + 0x2C);
        code1_2 = 0x26000000 | ((func_80015FE8() % 3 + type) << 16) | (M2C_FIELD(D_800DCB88, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(D_800DCB88, s16 *, 0x22) + (func_80015FE8() % 30) * 400);
        func_8001CBE8(code1_2, dir, M2C_FIELD(D_800DCB88, s32 *, 0x6C), (u8 *)D_800DCB88 + 0x2C);
        code1_3 = 0x26000000 | ((func_80015FE8() % 3 + type) << 16) | (M2C_FIELD(D_800DCB88, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(D_800DCB88, s16 *, 0x22) + (func_80015FE8() % 30) * 400);
        func_8001CBE8(code1_3, dir, M2C_FIELD(D_800DCB88, s32 *, 0x6C), (u8 *)D_800DCB88 + 0x2C);
        if (M2C_FIELD(D_800DCB88, u8 *, 3) < 0x41) {
            M2C_FIELD(D_800DCB88, u16 *, 0x3A) = (M2C_FIELD(D_800DCB88, u16 *, 0x3A) * 0x3BB) / 1000;
        }
        M2C_FIELD(D_800DCB88, u8 *, 3)--;
    } else {
        self = (u8 *)D_800DCB88;
        M2C_FIELD(self, s8 *, 1) = 0;
        M2C_FIELD(self, s8 *, 0) = 0;
        M2C_FIELD(self, s16 *, 0x18) = 0;
    }
}
