/* adapted from similar verified C in setupDiedemoCameraDefault in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void initDiedemoVcutArea(void); /* matched callee */
M2C_UNK prepareDiedemoActorFlags();                            /* extern */
M2C_UNK setupDiedemoCutState();                            /* extern */
M2C_UNK updateDiedemoCamera();                            /* extern */
extern s32 gDiedemoTargetY;
extern u16 gDiedemoOrbitAngle;
extern u16 gPlayerCdirY;
extern void *gPartsTable;
extern M2C_UNK gDiedemoCutTableBase;
extern M2C_UNK gDiedemoCamera;

/**
 * Resets the death-demo camera to its default view: sets the orbit radius, angle and eye offsets,
 * points the cut pointer at the first cut entry, seeds the eye/target from the actor position, then
 * refreshes the cut area, actor flags, view work and camera matrix.
 */
void setupDiedemoCameraDefault(void) {
    M2C_FIELD(&gDiedemoCamera, s32 *, 0x1DC) = 0xBB8;
    M2C_FIELD(&gDiedemoCamera, s16 *, 0x1B4) = 8;
    M2C_FIELD(&gDiedemoCamera, s16 *, 0x1EA) = 1;
    M2C_FIELD(&gDiedemoCamera, s16 *, 0x1E2) = 0x10;
    M2C_FIELD(&gDiedemoCamera, s16 *, 0x1B8) = 0;
    M2C_FIELD(&gDiedemoCamera, s32 *, 0x1E4) = 0;
    M2C_FIELD(&gDiedemoCamera, M2C_UNK **, 0x1F0) = (void *) (&gDiedemoCutTableBase + 0x19);
    gDiedemoOrbitAngle = gPlayerCdirY;
    M2C_FIELD(&gDiedemoCamera, s32 *, 0x1C4) = (s32) (M2C_FIELD(gPartsTable, s32 *, 0x60) - 0x3E8);
    M2C_FIELD(&gDiedemoCamera, s32 *, 0x1CC) = (s32) M2C_FIELD(gPartsTable, s32 *, 0x5C);
    M2C_FIELD(&gDiedemoCamera, s32 *, 0x1D4) = (s32) M2C_FIELD(gPartsTable, s32 *, 0x64);
    gDiedemoTargetY = M2C_FIELD(gPartsTable, s32 *, 0x60) - 0x12C;
    initDiedemoVcutArea();
    prepareDiedemoActorFlags();
    setupDiedemoCutState();
    updateDiedemoCamera();
}
