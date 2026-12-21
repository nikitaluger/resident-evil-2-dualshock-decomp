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

extern void *gEspCurrent;

/* Fields of the current ESP effect work area that this routine touches. */
typedef struct {
    /* 0x00 */ u8 state0;
    /* 0x01 */ u8 state1;
    /* 0x02 */ u8 routine;      /* index into gEspRoutines */
    /* 0x03 */ u8 pad03[0x15];
    /* 0x18 */ s16 timer;
} EspWorkHead;

/**
 * Steps the current ESP effect back one routine: while its routine index is nonzero it is
 * decremented, and once the index reaches zero the effect's state bytes and timer are cleared.
 */
void stepEspCurrentRoutine(void) {
    EspWorkHead *cur;

    cur = gEspCurrent;
    if (cur->routine != 0) {
        cur->routine--;
    } else {
        cur->state1 = 0;
        cur->state0 = 0;
        cur->timer = 0;
    }
}
