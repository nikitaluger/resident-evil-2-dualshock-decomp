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

extern char D_800ADE68[];

void *func_8008E1AC(void *arg0, void *arg1) {
    s16 temp_t7;
    s16 temp_t7_2;
    s16 temp_t7_3;
    s16 temp_t7_4;
    s16 temp_t7_5;
    s16 temp_t7_6;
    s16 var_t3;
    s16 var_t4;
    s16 var_t5;
    s16 var_t6;
    s32 temp_lo;
    s32 temp_t8;
    s32 temp_t8_2;
    s32 temp_t9;
    s32 temp_t9_2;
    s32 temp_t9_3;
    s32 temp_t9_4;
    s32 temp_t9_5;
    s32 temp_t9_6;
    s32 var_t0;
    s32 var_t1;
    s32 var_t2;

    temp_t7 = M2C_FIELD(arg0, s16 *, 0);
    if (temp_t7 < 0) {
        temp_t7_2 = -temp_t7;
        if (temp_t7_2 < 0) {

        }
        temp_t9 = *(D_800ADE68 + ((temp_t7_2 & 0xFFF) * 4));
        var_t3 = -(s16) temp_t9;
        var_t0 = temp_t9 >> 0x10;
    } else {
        temp_t9_2 = *(D_800ADE68 + ((temp_t7 & 0xFFF) * 4));
        var_t3 = (s16) temp_t9_2;
        var_t0 = temp_t9_2 >> 0x10;
    }
    temp_t7_3 = M2C_FIELD(arg0, s16 *, 2);
    if (temp_t7_3 < 0) {
        temp_t7_4 = -temp_t7_3;
        if (temp_t7_4 < 0) {

        }
        temp_t9_3 = *(D_800ADE68 + ((temp_t7_4 & 0xFFF) * 4));
        var_t4 = (s16) temp_t9_3;
        var_t6 = -var_t4;
        var_t1 = temp_t9_3 >> 0x10;
    } else {
        temp_t9_4 = *(D_800ADE68 + ((temp_t7_3 & 0xFFF) * 4));
        var_t6 = (s16) temp_t9_4;
        var_t4 = -var_t6;
        var_t1 = temp_t9_4 >> 0x10;
    }
    temp_t7_5 = M2C_FIELD(arg0, s16 *, 4);
    M2C_FIELD(arg1, s16 *, 4) = var_t6;
    temp_lo = var_t1 * var_t0;
    M2C_FIELD(arg1, s16 *, 0xA) = (s16) ((s32) -(var_t1 * var_t3) >> 0xC);
    if (temp_t7_5 < 0) {
        M2C_FIELD(arg1, s16 *, 0x10) = (s16) (temp_lo >> 0xC);
        temp_t7_6 = -temp_t7_5;
        if (temp_t7_6 < 0) {

        }
        temp_t9_5 = *(D_800ADE68 + ((temp_t7_6 & 0xFFF) * 4));
        var_t5 = -(s16) temp_t9_5;
        var_t2 = temp_t9_5 >> 0x10;
    } else {
        M2C_FIELD(arg1, s16 *, 0x10) = (s16) (temp_lo >> 0xC);
        temp_t9_6 = *(D_800ADE68 + ((temp_t7_5 & 0xFFF) * 4));
        var_t5 = (s16) temp_t9_6;
        var_t2 = temp_t9_6 >> 0x10;
    }
    M2C_FIELD(arg1, s16 *, 0) = (s16) ((s32) (var_t2 * var_t1) >> 0xC);
    M2C_FIELD(arg1, s16 *, 2) = (s16) ((s32) -(var_t5 * var_t1) >> 0xC);
    temp_t8 = (s32) (var_t2 * var_t4) >> 0xC;
    M2C_FIELD(arg1, s16 *, 6) = (s16) (((s32) (var_t5 * var_t0) >> 0xC) - ((s32) (temp_t8 * var_t3) >> 0xC));
    M2C_FIELD(arg1, s16 *, 0xC) = (s16) (((s32) (var_t5 * var_t3) >> 0xC) + ((s32) (temp_t8 * var_t0) >> 0xC));
    temp_t8_2 = (s32) (var_t5 * var_t4) >> 0xC;
    M2C_FIELD(arg1, s16 *, 8) = (s16) (((s32) (var_t2 * var_t0) >> 0xC) + ((s32) (temp_t8_2 * var_t3) >> 0xC));
    M2C_FIELD(arg1, s16 *, 0xE) = (s16) (((s32) (var_t2 * var_t3) >> 0xC) - ((s32) (temp_t8_2 * var_t0) >> 0xC));
    return arg1;
}
