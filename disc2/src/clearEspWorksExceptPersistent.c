/* identical to clearEspWorksExceptPersistent in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 gEspWorkEnd[];

/* ESP work entry layout: type at +0x1C (0 = inactive/skip), subtype at +0x1E
 * (type 5 keeps subtypes 2 and 3 alive). Entries are 0x7C bytes apart and the
 * array ends at gEspWorkEnd (start is 0x2E80 bytes before it). */

/**
 * Walks every ESP work entry (0x7C bytes each, ending at gEspWorkEnd) and
 * clears its first word, second byte and the s16 at +0x18 — except inactive
 * entries (type 0) and persistent type-5 entries with subtype 2 or 3. Used
 * at death-demo exit to wipe non-persistent ESP effects.
 */
void clearEspWorksExceptPersistent(void) {
    u8 *p;
    u8 *end;
    s32 clear;
    u8 type;
    u8 subtype;

    end = gEspWorkEnd;
    p = end - 0x2E80;
    do {
        p += 0x7C;
        type = p[0x1C];
        clear = 1;
        if (type == 0) {
            clear = 0;
        } else if (type == 5) {
            subtype = p[0x1E];
            if (subtype == 2) {
                clear = 0;
            }
            if (subtype == 3) {
                clear = 0;
            }
        }
        if (clear != 0) {
            p[1] = 0;
            *p = 0;
            *(s16 *)(p + 0x18) = 0;
        }
    } while (p != end);
}
