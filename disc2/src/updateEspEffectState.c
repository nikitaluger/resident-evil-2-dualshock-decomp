/* identical to updateEspEffectState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 randByte();
M2C_UNK checkEspWeaponHit();
extern void *gEspWork;

/**
 * Per-frame update for one ESP effect: while the effect's hit flag (0x4A) is set it counts frames and,
 * once the count reaches 16 and the effect's X extent passes 0x1000, runs a weapon-hit check. It then
 * runs the phase machine that expands the effect's Transx/Transy values for 30-37 frames, contracts
 * them for 90-100 frames, and finally clears the effect's routine and enable flags. Called through
 * gEspRoutineTable by updateEspWorkSystem.
 */
void updateEspEffectState(void) {
    s16 timer;
    s32 temp_v0_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s8 phase;

    if (M2C_FIELD(gEspWork, s16 *, 0x4A) != 0) {
        if (((u16) M2C_FIELD(gEspWork, u16 *, 0x16) >= 0x10U) && ((u16) M2C_FIELD(gEspWork, u16 *, 4) >= 0x1001U)) {
            checkEspWeaponHit();
        }
        M2C_FIELD(gEspWork, u16 *, 0x16) = (u16) (M2C_FIELD(gEspWork, u16 *, 0x16) + 1);
    }
    phase = M2C_FIELD(gEspWork, s8 *, 0x1B);
    switch (phase) {
    case 0:
        { void *p; p = gEspWork; M2C_FIELD(p, s8 *, 0) = 0; M2C_FIELD(p, s16 *, 0x18) = 0; }
        break;
    case 1:
        if (M2C_FIELD(gEspWork, s16 *, 0x42) != 0) {
            M2C_FIELD(gEspWork, s16 *, 0x42) = (s16) (M2C_FIELD(gEspWork, s16 *, 0x42) - 1);
            M2C_FIELD(gEspWork, u16 *, 4) = (u16) ((M2C_FIELD(gEspWork, u16 *, 4) * 0x3DE) / 1000);
            M2C_FIELD(gEspWork, u16 *, 6) = (u16) ((M2C_FIELD(gEspWork, u16 *, 6) * 0x3D4) / 1000);
        } else {
            M2C_FIELD(gEspWork, s8 *, 0x1B) = 0;
        }
        break;
    case 2:
        if (M2C_FIELD(gEspWork, s16 *, 0x42) != 0) {
            M2C_FIELD(gEspWork, s16 *, 0x42) = (s16) (M2C_FIELD(gEspWork, s16 *, 0x42) - 1);
            M2C_FIELD(gEspWork, u16 *, 4) = (u16) ((M2C_FIELD(gEspWork, u16 *, 4) * 0x3F1) / 1000);
            M2C_FIELD(gEspWork, u16 *, 6) = (u16) ((M2C_FIELD(gEspWork, u16 *, 6) * 0x3EA) / 1000);
        } else {
            M2C_FIELD(gEspWork, s8 *, 0x1B) = 1;
            M2C_FIELD(gEspWork, s16 *, 0x42) = (s16) ((randByte() % 11) + 0x5A);
        }
        break;
    case 3:
        timer = M2C_FIELD(gEspWork, s16 *, 0x42);
        if (timer != 0) {
            M2C_FIELD(gEspWork, s16 *, 0x42) = (s16) (timer - 1);
        } else {
            M2C_FIELD(gEspWork, s8 *, 0x1B) = 2;
            M2C_FIELD(gEspWork, s16 *, 0x42) = (s16) ((randByte() % 8) + 0x1E);
        }
        break;
    }
}
