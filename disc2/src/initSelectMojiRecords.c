/* identical to initSelectMojiRecords in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK copySelectMojiRecord(void *, void *);              /* extern */
M2C_UNK func_801C283C();                            /* extern */
extern void *g_selectMojiWork;
extern M2C_UNK D_801C2B98;

void initSelectMojiRecords(void) {
    s32 var_s0;
    u32 var_s2;
    void *temp_s3;
    void *var_s1;

    temp_s3 = g_selectMojiWork;
    func_801C283C();
    var_s2 = 0;
    var_s1 = (M2C_UNK *)((s8 *)&D_801C2B98 + 0x38);
    var_s0 = 0x128;
    do {
        copySelectMojiRecord(temp_s3 + var_s0, var_s1);
        var_s1 += 0x10;
        var_s2 += 1;
        var_s0 += 0x10;
    } while (var_s2 < 0x8DU);
    M2C_FIELD(temp_s3, s8 *, 3) = 0;
}
