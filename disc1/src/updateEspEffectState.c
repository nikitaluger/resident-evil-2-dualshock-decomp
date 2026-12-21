typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 Rnd();
M2C_UNK espCheckEnemyHit();
extern void *gEspCurrent;

/**
 * Updates the current ESP effect's timed scaling/state machine, advancing its animation state and
 * shrinking or cycling scale values.
 */
void updateEspEffectState(void) {
    s16 timer;
    s32 temp_v0_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s8 state;

    if (M2C_FIELD(gEspCurrent, s16 *, 0x4A) != 0) {
        if (((u16) M2C_FIELD(gEspCurrent, u16 *, 0x16) >= 0x10U) && ((u16) M2C_FIELD(gEspCurrent, u16 *, 4) >= 0x1001U)) {
            espCheckEnemyHit();
        }
        M2C_FIELD(gEspCurrent, u16 *, 0x16) = (u16) (M2C_FIELD(gEspCurrent, u16 *, 0x16) + 1);
    }
    state = M2C_FIELD(gEspCurrent, s8 *, 0x1B);
    switch (state) {
    case 0:
        { void *p; p = gEspCurrent; M2C_FIELD(p, s8 *, 0) = 0; M2C_FIELD(p, s16 *, 0x18) = 0; }
        break;
    case 1:
        if (M2C_FIELD(gEspCurrent, s16 *, 0x42) != 0) {
            M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) (M2C_FIELD(gEspCurrent, s16 *, 0x42) - 1);
            M2C_FIELD(gEspCurrent, u16 *, 4) = (u16) ((M2C_FIELD(gEspCurrent, u16 *, 4) * 0x3DE) / 1000);
            M2C_FIELD(gEspCurrent, u16 *, 6) = (u16) ((M2C_FIELD(gEspCurrent, u16 *, 6) * 0x3D4) / 1000);
        } else {
            M2C_FIELD(gEspCurrent, s8 *, 0x1B) = 0;
        }
        break;
    case 2:
        if (M2C_FIELD(gEspCurrent, s16 *, 0x42) != 0) {
            M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) (M2C_FIELD(gEspCurrent, s16 *, 0x42) - 1);
            M2C_FIELD(gEspCurrent, u16 *, 4) = (u16) ((M2C_FIELD(gEspCurrent, u16 *, 4) * 0x3F1) / 1000);
            M2C_FIELD(gEspCurrent, u16 *, 6) = (u16) ((M2C_FIELD(gEspCurrent, u16 *, 6) * 0x3EA) / 1000);
        } else {
            M2C_FIELD(gEspCurrent, s8 *, 0x1B) = 1;
            M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) ((Rnd() % 11) + 0x5A);
        }
        break;
    case 3:
        timer = M2C_FIELD(gEspCurrent, s16 *, 0x42);
        if (timer != 0) {
            M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) (timer - 1);
        } else {
            M2C_FIELD(gEspCurrent, s8 *, 0x1B) = 2;
            M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) ((Rnd() % 8) + 0x1E);
        }
        break;
    }
}
