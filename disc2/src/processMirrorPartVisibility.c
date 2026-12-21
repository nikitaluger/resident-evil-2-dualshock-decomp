/* identical to func_8002EC70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 CheckMirrorVisible();
extern void *gRoomWork;
extern u8 gMirrorMode;
extern s16 gViewIndex;

/**
 * Updates mirror-visibility flags for each entity part: for parts marked for mirror checks, clears the
 * hidden bit then hides the part again if CheckMirrorVisible says it is not visible in the current
 * mirror view.
 */
void processMirrorPartVisibility(void *entity) {
    char *part;
    s32 mirrorView;
    s32 flags;
    u8 mirrorMode;
    u32 remaining;

    part = M2C_FIELD(entity, s32 **, 0x1A4);
    remaining = M2C_FIELD(entity, u8 *, 0x107);
    mirrorMode = gMirrorMode;
    mirrorView = M2C_FIELD(gRoomWork, s32 *, 0x24) + (gViewIndex << 5);
    do {
        flags = *(s32 *)part;
        if (flags & 0x8000) {
            *(s32 *)part = flags & ~0x4000;
            if (!(CheckMirrorVisible(mirrorView, mirrorMode & 0xFF, part + 0x5C) & 0xFF)) {
                *(s32 *)part |= 0x4000;
            }
        }
        remaining -= 1;
        part += 0xAC;
    } while (remaining != 0);
}


