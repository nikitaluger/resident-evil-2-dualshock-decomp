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

extern u8 D_800D8C8A[];
extern u8 D_800E8720;

typedef struct {
    char pad0[0x1C];
    void *data;
} SceTask;

/**
 * SCE command that toggles scaling of a global volume/value by a script-supplied percent.
 * On first call it saves the current value and applies the percent; on the next call it restores it.
 */
s32 sceToggleVolumeScale(void *arg0) {
    if ((D_800D8C8A[0] & 0xFF) == 0xFF) {
        D_800D8C8A[0] = D_800E8720;
        D_800E8720 = (D_800E8720 * M2C_FIELD((((SceTask *) arg0)->data), u8 *, 1)) / 100;
    } else {
        D_800E8720 = D_800D8C8A[0];
        D_800D8C8A[0] = 0xFF;
    }
    (((SceTask *) arg0)->data) = (void *) ((((SceTask *) arg0)->data) + 2);
    return 1;
}
