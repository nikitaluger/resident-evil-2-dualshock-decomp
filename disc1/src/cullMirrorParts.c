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

s32 checkMirrorCutPlane();
extern void *gCurrentRoom;
extern u8 gMirrorFlag;
extern s16 gCutNo;

/**
 * Tests each active mirrored entity part against the current mirror cut plane and toggles its hidden
 * flag accordingly.
 */
void cullMirrorParts(void *work) {
    char *part;
    s32 cutPlane;
    s32 flags;
    u8 mirrorFlag;
    u32 partCount;

    part = M2C_FIELD(work, s32 **, 0x1A4);
    partCount = M2C_FIELD(work, u8 *, 0x107);
    mirrorFlag = gMirrorFlag;
    cutPlane = M2C_FIELD(gCurrentRoom, s32 *, 0x24) + (gCutNo << 5);
    do {
        flags = *(s32 *)part;
        if (flags & 0x8000) {
            *(s32 *)part = flags & ~0x4000;
            if (!(checkMirrorCutPlane(cutPlane, mirrorFlag & 0xFF, part + 0x5C) & 0xFF)) {
                *(s32 *)part |= 0x4000;
            }
        }
        partCount -= 1;
        part += 0xAC;
    } while (partCount != 0);
}


