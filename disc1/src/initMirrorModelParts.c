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

s32 buildModelVertexArrays(void *, s32); /* matched callee */
extern s32 gRodemBufPtr[];
extern M2C_UNK updateMirrorJoints;
extern M2C_UNK noopCallback;

/**
 * Initializes the mirror-aware part of a model work: raises 0x4000 in its joint block,
 * installs the mirror joint updater and a no-op secondary callback, builds the vertex
 * arrays on first use, then clears the per-frame part fields and marks the parts ready.
 */
void initMirrorModelParts(void *pModel) {
    s32 *pFlags;

    pFlags = M2C_FIELD(pModel, s32 **, 0x198);
    *pFlags |= 0x4000;
    M2C_FIELD(pModel, M2C_UNK **, 0x204) = &updateMirrorJoints;
    M2C_FIELD(pModel, M2C_UNK **, 0x208) = &noopCallback;
    if (!(M2C_FIELD(pModel, u16 *, 0x10E) & 0x80)) {
        gRodemBufPtr[0] = buildModelVertexArrays(pModel, gRodemBufPtr[0]);
    }
    M2C_FIELD(pModel, s16 *, 0x21C) = 0;
    M2C_FIELD(pModel, s16 *, 0x224) = 0;
    M2C_FIELD(pModel, s16 *, 0x220) = 0;
    M2C_FIELD(pModel, s8 *, 0x223) = 0;
    M2C_FIELD(pModel, s8 *, 0x151) = 0;
    M2C_FIELD(pModel, u16 *, 0x10E) = (u16) (M2C_FIELD(pModel, u16 *, 0x10E) | 0x80);
}
