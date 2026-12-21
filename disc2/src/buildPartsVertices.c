/* identical to buildPartsVertices in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 buildVertexArrays(); /* extern */
extern M2C_UNK gJointVertexTable0;
extern M2C_UNK gJointVertexTable1;
extern M2C_UNK gJointVertexTable2;
extern M2C_UNK gJointVertexTable3;
extern M2C_UNK gJointVertexTable4;

/**
 * Builds the five joint vertex-array sets for a model's part data by packing each joint table into the
 * work buffer in sequence. Returns the next free buffer position after the last packed table.
 */
void buildPartsVertices(M2C_UNK *work, M2C_UNK *buffer) {
    M2C_UNK cursor;

    cursor = buildVertexArrays(work, M2C_FIELD(work, M2C_UNK **, 0x198), &gJointVertexTable0, buffer);
    cursor = buildVertexArrays(work, M2C_FIELD(work, M2C_UNK **, 0x198), &gJointVertexTable1, cursor);
    cursor = buildVertexArrays(work, M2C_FIELD(work, M2C_UNK **, 0x198), &gJointVertexTable2, cursor);
    cursor = buildVertexArrays(work, M2C_FIELD(work, M2C_UNK **, 0x198), &gJointVertexTable3, cursor);
    cursor = buildVertexArrays(work, M2C_FIELD(work, M2C_UNK **, 0x198), &gJointVertexTable4, cursor);
}
