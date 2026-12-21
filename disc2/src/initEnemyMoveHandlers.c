/* identical to func_8005E41C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK *D_800CFF14;
extern M2C_UNK *D_800CFF18;
extern M2C_UNK *D_800CFF1C;
extern M2C_UNK *D_800CFF20;
extern M2C_UNK *D_800CFF24;
extern M2C_UNK *D_800CFF28;
extern M2C_UNK *D_800CFF2C;
extern M2C_UNK *D_800CFF30;
extern M2C_UNK *D_800CFF34;
extern M2C_UNK *D_800CFF38;
extern M2C_UNK *D_800CFF3C;
extern M2C_UNK *D_800CFF40;
extern M2C_UNK *D_800CFF44;
extern M2C_UNK *D_800CFF48;
extern M2C_UNK *D_800CFF4C;
extern M2C_UNK *D_800CFF50;
extern M2C_UNK *D_800CFF54;
extern M2C_UNK *D_800CFF58;
extern M2C_UNK *D_800CFF5C;
extern M2C_UNK *D_800CFF60;
extern M2C_UNK *D_800CFF64;
extern M2C_UNK *D_800CFF68;
extern M2C_UNK *D_800CFF6C;
extern M2C_UNK *D_800CFF70;
extern M2C_UNK *D_800CFF74;
extern M2C_UNK *D_800CFF78;
extern M2C_UNK *D_800CFF7C;
extern M2C_UNK *D_800CFF80;
extern M2C_UNK updateEnemy;

/**
 * Initialises the enemy move-handler table: the 28 function-pointer slots from D_800CFF14 through
 * D_800CFF80 are all pointed at updateEnemy, the shared enemy update routine, so every enemy type
 * starts with the default handler.
 */
void initEnemyMoveHandlers(void) {
    D_800CFF14 = &updateEnemy;
    D_800CFF18 = &updateEnemy;
    D_800CFF1C = &updateEnemy;
    D_800CFF20 = &updateEnemy;
    D_800CFF24 = &updateEnemy;
    D_800CFF28 = &updateEnemy;
    D_800CFF2C = &updateEnemy;
    D_800CFF30 = &updateEnemy;
    D_800CFF34 = &updateEnemy;
    D_800CFF38 = &updateEnemy;
    D_800CFF3C = &updateEnemy;
    D_800CFF40 = &updateEnemy;
    D_800CFF44 = &updateEnemy;
    D_800CFF48 = &updateEnemy;
    D_800CFF4C = &updateEnemy;
    D_800CFF50 = &updateEnemy;
    D_800CFF54 = &updateEnemy;
    D_800CFF58 = &updateEnemy;
    D_800CFF5C = &updateEnemy;
    D_800CFF60 = &updateEnemy;
    D_800CFF64 = &updateEnemy;
    D_800CFF68 = &updateEnemy;
    D_800CFF6C = &updateEnemy;
    D_800CFF70 = &updateEnemy;
    D_800CFF74 = &updateEnemy;
    D_800CFF78 = &updateEnemy;
    D_800CFF7C = &updateEnemy;
    D_800CFF80 = &updateEnemy;
}
