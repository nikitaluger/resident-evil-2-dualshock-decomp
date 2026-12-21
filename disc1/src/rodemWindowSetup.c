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

extern void *gRodemWorkBuf;
extern u16 gRodemEntryTable;
extern u16 gRodemYOffset;

/* RODEM terminal window setup: writes the window rectangle (width/height), Y position from gRodemYOffset+0x8E, color, and flag fields into the RODEM work buffer at the given offsets. Called by updateRodemWindow during open/close animation. */ void rodemWindowSetup(u32 beFlg, u32 width, u32 height, u32 color) {
    s8 *work;
    u16 baseY;

    work = (s8 *)gRodemWorkBuf;
    M2C_FIELD(work, u8 *, 0x30F) = (u8)beFlg;
    M2C_FIELD(work, u8 *, 0x30E) = (u8)color;
    M2C_FIELD(work, u16 *, 0x300) = gRodemEntryTable + 0x30;
    baseY = gRodemYOffset;
    M2C_FIELD(work, u16 *, 0x304) = (u16)width;
    M2C_FIELD(work, u16 *, 0x306) = (u16)height;
    M2C_FIELD(work, u8 *, 0x31F) = (u8)beFlg;
    M2C_FIELD(work, u8 *, 2) = 1;
    M2C_FIELD(work, u8 *, 3) = 0;
    M2C_FIELD(work, u8 *, 0x2DE) = 0;
    M2C_FIELD(work, u16 *, 0x302) = baseY + 0x8E;
}
