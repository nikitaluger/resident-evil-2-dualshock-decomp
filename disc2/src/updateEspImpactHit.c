/* identical to updateEspImpactHit in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK spawnEsp(M2C_UNK, M2C_UNK, void *, s16 *); /* extern */
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK padVibFadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *checkEntityHit(s32 *, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK soundEffect(M2C_UNK, s32 *);              /* extern */
extern void *gEspWork;

/**
 * Updates an ESP burst effect: shrinks its size each frame, checks the effect position against
 * entities, and on a hit spawns impact sparks and a sound before resetting the effect. The state byte
 * selects a simpler shrink-only path.
 */
void updateEspImpactHit(void) {
    s32 pos[3];
    s16 delta[3];
    s8 state;
    void *pHit;
    void *pEsp;

    if (M2C_FIELD(gEspWork, s8 *, 0x1B) == 3) {
        M2C_FIELD(gEspWork, u16 *, 4) = (u16) ((M2C_FIELD(gEspWork, u16 *, 4) * 0x5D) / 100);
        M2C_FIELD(gEspWork, u16 *, 6) = (u16) ((M2C_FIELD(gEspWork, u16 *, 6) * 0x62) / 100);
        return;
    }
    M2C_FIELD(gEspWork, u16 *, 4) = (u16) ((M2C_FIELD(gEspWork, u16 *, 4) * 0x67) / 100);
    pos[0] = (s32) M2C_FIELD(gEspWork, s16 *, 0x3C);
    pos[1] = (s32) M2C_FIELD(gEspWork, s16 *, 0x3E);
    pos[2] = (s32) M2C_FIELD(gEspWork, s16 *, 0x40);
    pHit = checkEntityHit(pos, 0x258, 5);
    if (pHit != NULL) {
        state = M2C_FIELD(gEspWork, s8 *, 0x1B);
        if (state == 0) {
            M2C_FIELD(gEspWork, s8 *, 0x1B) = (s8) (state | 0x80);
            pos[0] = (s32) M2C_FIELD(gEspWork, s16 *, 0x34);
            pos[1] = (s32) M2C_FIELD(gEspWork, s16 *, 0x36);
            pos[2] = (s32) M2C_FIELD(gEspWork, s16 *, 0x38);
            soundEffect(0x031D0001, pos);
            delta[0] = pos[0] - M2C_FIELD(pHit, s32 *, 0x38);
            delta[1] = pos[1] - M2C_FIELD(pHit, s32 *, 0x3C);
            delta[2] = pos[2] - M2C_FIELD(pHit, s32 *, 0x40);
            spawnEsp(0x030F1000, 0, pHit + 0x24, delta);
        }
        pEsp = gEspWork;
        M2C_FIELD(pEsp, s8 *, 1) = 0;
        M2C_FIELD(pEsp, s8 *, 0) = 0;
        M2C_FIELD(pEsp, s16 *, 0x18) = 0;
        if ((u8) M2C_FIELD(pHit, u8 *, 8) < 0x10U) {
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        }
    }
}
