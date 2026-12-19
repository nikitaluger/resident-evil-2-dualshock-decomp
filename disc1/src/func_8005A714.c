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

void func_8005B2E4();
s32 TaskSleep();
s32 SsSeqFadeOutWrapper();
s32 SsIsEos();
extern char D_800A80B0[];
extern u8 gSystemFlg[];
extern s16 D_800D481C;
extern s16 D_800D481E;
extern u8 D_800D75C8[];
extern s8 D_800D75CA;
extern u8 D_800D75D0[];
extern s8 D_800D75D2;
extern u8 D_800D7856;
extern u8 D_800D7857;
extern void * volatile D_800DFD64;

void func_8005A714(void) {
    s32 var_s0;
    s32 *temp_cfb;
    s32 temp_sum;
    void *temp_a0;
    void *temp_v0;
    u8 *temp_c8;
    u8 *temp_d0;

    temp_cfb = gSystemFlg;
    if (!(*temp_cfb & 0x2000)) {
        temp_sum = (s32) temp_cfb + 0x4B5C;
        temp_v0 = (*(D_800A80B0 + D_800D481C) * 2) + temp_sum;
        temp_a0 = temp_v0 + (D_800D481E * 2);
        D_800DFD64 = temp_v0;
        D_800DFD64 = temp_a0;
        if ((M2C_FIELD(temp_a0, u8 *, 0) & 0x3F) != (D_800D7856 & 0x3F)) {
            func_8005B2E4(0x5AU, 0x16);
            return;
        }
        if ((M2C_FIELD(temp_a0, u8 *, 1) & 0x3F) != (D_800D7857 & 0x3F)) {
            temp_c8 = D_800D75C8;
            if ((*temp_c8 == 1) && ((SsIsEos(D_800D75CA, 0) << 0x10) != 0)) {
                SsSeqFadeOutWrapper(D_800D75CA, 0x7F, 0x5A);
                *temp_c8 = 0x32;
            }
            temp_d0 = D_800D75D0;
            if ((*temp_d0 == 1) && ((SsIsEos(D_800D75D2, 0) << 0x10) != 0)) {
                SsSeqFadeOutWrapper(D_800D75D2, 0x7F, 0x5A);
                *temp_d0 = 0x32;
            }
        }
        var_s0 = 0x5A;
        do {
            var_s0--;
            TaskSleep(1);
        } while (var_s0 != 0);
    }
}
