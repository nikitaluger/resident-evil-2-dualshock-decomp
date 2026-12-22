/* identical to func_8005E200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct { u8 *pRoom; u32 pad; u8 *pFree_work; } GLOBAL_T;
s32 buildJointVertexArrays(void *, s32); /* matched callee */
extern GLOBAL_T gRoomWork;
extern M2C_UNK renderJointPart;
extern M2C_UNK noopCallback;

/**
 * Initializes joint-model rendering for a work object: marks the part active,
 * installs joint/no-op draw callbacks, builds vertex arrays once, and clears motion/state fields.
 */
void initJointModelParts(void *arg0) {
    s32 *partWork;

    partWork = M2C_FIELD(arg0, s32 **, 0x198);
    *partWork |= 0x4000;
    M2C_FIELD(arg0, M2C_UNK **, 0x204) = &renderJointPart;
    M2C_FIELD(arg0, M2C_UNK **, 0x208) = &noopCallback;
    if (!(M2C_FIELD(arg0, u16 *, 0x10E) & 0x80)) {
        gRoomWork.pFree_work = (u8 *)buildJointVertexArrays(arg0, (s32)gRoomWork.pFree_work);
    }
    M2C_FIELD(arg0, s16 *, 0x21C) = 0;
    M2C_FIELD(arg0, s16 *, 0x224) = 0;
    M2C_FIELD(arg0, s16 *, 0x220) = 0;
    M2C_FIELD(arg0, s8 *, 0x223) = 0;
    M2C_FIELD(arg0, s8 *, 0x151) = 0;
    M2C_FIELD(arg0, u16 *, 0x10E) = (u16) (M2C_FIELD(arg0, u16 *, 0x10E) | 0x80);
}
