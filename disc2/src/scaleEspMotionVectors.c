/* identical to ScaleEspMotionByMagnitude in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to scaleEspMotionVectors (matched), with its names changed by decompdecomp */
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

typedef struct {
    u8 pad[8];
    s8 Add_x; s8 Add_y; s8 Add_z; u8 padb;
    s16 Speed_x; s16 Speed_y; s16 Speed_z;
    u8 pad2[0x3A - 0x12];
    u16 Mag;
} ESP_WORK;

extern ESP_WORK *gEspWork;
void stepEspAnim(void);

/**
 * Steps the current ESP effect's animation, then scales its additive offset and speed vectors by the
 * effect magnitude divided by 3000. This makes the effect's motion shrink or grow with its configured
 * magnitude.
 */
void scaleEspMotionVectors(void) {
    stepEspAnim();
    gEspWork->Add_x = (s8) ((s32) gEspWork->Add_x * gEspWork->Mag / 3000);
    gEspWork->Add_y = (s8) ((s32) gEspWork->Add_y * gEspWork->Mag / 3000);
    gEspWork->Add_z = (s8) ((s32) gEspWork->Add_z * gEspWork->Mag / 3000);
    gEspWork->Speed_x = (s16) ((s32) gEspWork->Speed_x * gEspWork->Mag / 3000);
    gEspWork->Speed_y = (s16) ((s32) gEspWork->Speed_y * gEspWork->Mag / 3000);
    gEspWork->Speed_z = (s16) ((s32) gEspWork->Speed_z * gEspWork->Mag / 3000);
}
