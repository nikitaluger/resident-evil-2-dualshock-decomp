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

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

void VectorNormal(s32, s32 *);              /* extern */
extern u8 gAttenuatedMarkerTable[];
extern u8 readMemoryCardFile[];
extern u8 readMemoryCardDirectory[];

/**
 * Normalizes a marker delta vector, scales it by the marker entry's radius factor, and stores the
 * resulting vector and scaled RGB color into the marker draw work arrays.
 */
void setupAttenuatedMarkerDraw(s32 markerIndex, s32 deltaVec, u8 *color) {
    s32 normal[3];
    s32 entryOffset;
    u8 *outColor;
    u8 *markerEntry;
    u8 *outVec;

    markerEntry = (markerIndex * 0x10) + gAttenuatedMarkerTable;
    entryOffset = markerIndex << 5;
    outVec = entryOffset + &readMemoryCardFile[0xFC];
    outColor = entryOffset + &readMemoryCardDirectory[0x5C];
    VectorNormal(deltaVec, normal);
    *(s16 *)(outVec + 0) = (s16)(normal[0] * -(s32)markerEntry[4]);
    *(s16 *)(outVec + 2) = (s16)(normal[1] * -(s32)markerEntry[4]);
    *(s16 *)(outVec + 4) = (s16)(normal[2] * -(s32)markerEntry[4]);
    *(s16 *)(outColor + 0) = (s16)(color[0] * 0x10);
    *(s16 *)(outColor + 6) = (s16)(color[1] * 0x10);
    *(s16 *)(outColor + 0xC) = (s16)(color[2] * 0x10);
}
