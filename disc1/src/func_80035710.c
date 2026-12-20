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

s32 buildModelGt3Primitives();
s32 PresetObjectGT4_neo();
s32 Mapping_tmd();
extern s32 gRodemBufPtr;
extern s32 D_800CE54C;
extern char gRoomObjects[];

void func_80035710(s32 arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = (arg0 * 0x1F8) + gRoomObjects;
    if (D_800CE54C != arg1) {
        D_800CE54C = arg1;
        Mapping_tmd(1, arg1, M2C_FIELD(temp_s1, u8 *, 0x104), M2C_FIELD(temp_s1, u8 *, 0x105));
    }
    temp_s0 = temp_s1 + 0x10;
    M2C_FIELD(temp_s1, s32 *, 0x14) = (s32) (arg1 + 0xC);
    M2C_FIELD(temp_s1, s32 *, 4) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) (arg1 + 0x28);
    M2C_FIELD(temp_s1, s32 *, 0x7C) = 0x808080;
    temp_v0 = buildModelGt3Primitives(temp_s0, gRodemBufPtr, 0);
    gRodemBufPtr = temp_v0;
    gRodemBufPtr = PresetObjectGT4_neo(temp_s0, temp_v0, 0);
}


