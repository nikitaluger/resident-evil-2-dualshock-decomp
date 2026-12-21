/* identical to func_800429C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK RotMatrix(void *, void *);              /* extern */

/* Animates a rotating door/part: steps its angle (clamped to 0..0x200), accumulates rotation, rebuilds the rotation matrix at the part's local matrix, then clears the busy flag. */ void doorPartRotationUpdate(void *part) {
    s32 partWork;
    u16 newAngle;
    u16 newAngle2;
    u8 partKind;
    void *matDst;
    void *rot;

    if ((M2C_FIELD(part, u16 *, 0x10E) & 0xFFF) == 0x12) {
        partWork = M2C_FIELD(part, s32 *, 0x198);
        partKind = M2C_FIELD(part, u8 *, 8);
        rot = partWork + 0xAC0;
        if ((partKind & 1) && (partKind < 0xAU)) {
            rot = partWork + 0xD70;
        }
        if (M2C_FIELD(part, u8 *, 8) == 0xE) {
            rot += 0xAC;
        }
        if (M2C_FIELD(rot, s8 *, 0x7A) == 0) {
            newAngle = M2C_FIELD(rot, u16 *, 0x86) - 8;
            M2C_FIELD(rot, u16 *, 0x86) = newAngle;
            matDst = rot + 0x68;
            if ((s32) ((u32) newAngle << 0x10) < 0) {
                M2C_FIELD(rot, u16 *, 0x86) = 0U;
            }
        } else {
            newAngle2 = M2C_FIELD(rot, u16 *, 0x86) + 0x20;
            M2C_FIELD(rot, u16 *, 0x86) = newAngle2;
            matDst = rot + 0x68;
            if ((s16) newAngle2 >= 0x201) {
                M2C_FIELD(rot, u16 *, 0x86) = 0x200U;
            }
        }
        M2C_FIELD(rot, u16 *, 0x6A) = (u16) (M2C_FIELD(rot, u16 *, 0x6A) + M2C_FIELD(rot, u16 *, 0x86));
        RotMatrix(matDst, rot + 0x18);
        M2C_FIELD(rot, s8 *, 0x7A) = 0;
    }
}


