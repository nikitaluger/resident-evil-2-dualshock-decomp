/* identical to func_80039514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80039800(u8 *arg0);
u8 *func_800397D4(u8 *arg0);
extern u8 *D_800A264C;
extern u8 D_800EABE0[];

typedef struct { unsigned char field_0; signed char field_1; short field_2; short field_4; short field_6; } __repair_record_D_800A2690;
void func_80039530(s32 Time, s32 Power, s32 Attr) {
    u8 *pReq;
    s32 Time_sav;

    Time_sav = Time;
    pReq = D_800EABE0;
    if (((u32)func_80039800(pReq) < 0x20) && (Time_sav != 0)) {
        D_800A264C = func_800397D4(pReq);
        ((__repair_record_D_800A2690*)D_800A264C)->field_0 = 1;
        ((__repair_record_D_800A2690*)D_800A264C)->field_4 = (s16)Time;
        ((__repair_record_D_800A2690*)D_800A264C)->field_1 = (s8)Power;
        ((__repair_record_D_800A2690*)D_800A264C)->field_2 = (s16)Attr;
        ((__repair_record_D_800A2690*)D_800A264C)->field_6 = 0;
    }
}
