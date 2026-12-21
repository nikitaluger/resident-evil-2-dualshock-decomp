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

M2C_UNK DrawSync(M2C_UNK);                     /* extern */
M2C_UNK LoadImage(s16 *, M2C_UNK);              /* extern */
M2C_UNK storeImageRect(s16 *, M2C_UNK);              /* extern */

/* Copies a fixed rect {0x1C0,0x100,0x40,0x100}, then loads or clears the status screen image at 0x801B5000 depending on isLoad, and waits for the GPU to finish. */ void statusLoadScreenImage(s32 isLoad) {
    s16 rect[4];

    rect[0] = 0x1C0;
    rect[1] = 0x100;
    rect[2] = 0x40;
    rect[3] = 0x100;
    if (isLoad != 0) {
        LoadImage(rect, 0x801B5000);
    } else {
        storeImageRect(rect, 0x801B5000);
    }
    DrawSync(0);
}
