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

/**
 * Animates the gatling gun barrel spin: for weapon type 0x12 it picks the gatling barrel part, ramps
 * its spin timer down when inactive or up when active, applies the accumulated spin to the part's Y
 * rotation, rebuilds the part matrix, and clears the spin-active flag.
 */
void gatlingRot(void *pEm) {
    s32 partsBase;
    u16 timer3Dec;
    u16 timer3Inc;
    u8 id;
    void *pRot;
    void *pPart;

    if ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) == 0x12) {
        partsBase = M2C_FIELD(pEm, s32 *, 0x198);
        id = M2C_FIELD(pEm, u8 *, 8);
        pPart = partsBase + 0xAC0;
        if ((id & 1) && (id < 0xAU)) {
            pPart = partsBase + 0xD70;
        }
        if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
            pPart += 0xAC;
        }
        if (M2C_FIELD(pPart, s8 *, 0x7A) == 0) {
            timer3Dec = M2C_FIELD(pPart, u16 *, 0x86) - 8;
            M2C_FIELD(pPart, u16 *, 0x86) = timer3Dec;
            pRot = pPart + 0x68;
            if ((s32) ((u32) timer3Dec << 0x10) < 0) {
                M2C_FIELD(pPart, u16 *, 0x86) = 0U;
            }
        } else {
            timer3Inc = M2C_FIELD(pPart, u16 *, 0x86) + 0x20;
            M2C_FIELD(pPart, u16 *, 0x86) = timer3Inc;
            pRot = pPart + 0x68;
            if ((s16) timer3Inc >= 0x201) {
                M2C_FIELD(pPart, u16 *, 0x86) = 0x200U;
            }
        }
        M2C_FIELD(pPart, u16 *, 0x6A) = (u16) (M2C_FIELD(pPart, u16 *, 0x6A) + M2C_FIELD(pPart, u16 *, 0x86));
        RotMatrix(pRot, pPart + 0x18);
        M2C_FIELD(pPart, s8 *, 0x7A) = 0;
    }
}


