/* identical to func_8003F8E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void moveActorByVelocity(void *arg0, s32 arg1);
s32 isActionInputPressed(void);
s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void soundEffect(u32 arg0, void *arg1);

/**
 * State machine for an enemy falling-slam sequence.
 * It starts the fall animation and downward speed, triggers impact sound/shake on landing,
 * waits through a recovery timer that action-button input shortens, then plays the get-up animation.
 */
void updateEnemyFallingSlamAction(void *entity) {
    s32 animResult;
    s16 fallSpeed;
    s32 recoveryTimer;

    switch (M2C_FIELD(entity, u8 *, 6)) {
    case 0:
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30002;
        M2C_FIELD(entity, u8 *, 6) = 1;
        M2C_FIELD(entity, s16 *, 0x144) = -800;
        M2C_FIELD(entity, s16 *, 0x146) = 0;
        M2C_FIELD(entity, s16 *, 0x148) = 0;
        M2C_FIELD(entity, u8 *, 0x1D3) |= 0x80;
        M2C_FIELD(entity, u8 *, 0x1C0) |= 0x12;
        soundEffect(0x4010001, (s8 *)entity + 0x38);
        M2C_FIELD(entity, s32 *, 0) &= ~4;
    case 1:
        if (M2C_FIELD(entity, u8 *, 0x14E) == 0) {
            M2C_FIELD(entity, u8 *, 6) = 2;
        }
        moveActorByVelocity(entity, 0);
        advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x188), M2C_FIELD(entity, s32 *, 0x18C), 0x400);
        M2C_FIELD(entity, u16 *, 0x144) = M2C_FIELD(entity, u16 *, 0x144) + 0x96;
        if ((M2C_FIELD(entity, s32 *, 0x110) & 1) != 0) {
            M2C_FIELD(entity, u8 *, 6) = 5;
        }
        break;
    case 2:
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30003;
        M2C_FIELD(entity, u8 *, 6) = 3;
        soundEffect(0x22A0001, (s8 *)entity + 0x38);
    case 3:
        moveActorByVelocity(entity, 0);
        animResult = advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x188), M2C_FIELD(entity, s32 *, 0x18C), 0x400);
        M2C_FIELD(entity, u8 *, 6) = M2C_FIELD(entity, u8 *, 6) + animResult;
        fallSpeed = (s16)(M2C_FIELD(entity, u16 *, 0x144) + 0xF);
        M2C_FIELD(entity, s16 *, 0x144) = fallSpeed;
        if (0 < (s32)((u32)fallSpeed << 0x10)) {
            M2C_FIELD(entity, s16 *, 0x144) = 0;
        }
        break;
    case 4:
        M2C_FIELD(entity, s32 *, 4) = 1;
        M2C_FIELD(entity, u8 *, 0x1D3) = 0;
        M2C_FIELD(entity, u8 *, 0x1C0) &= 0xED;
        return;
    case 5:
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30000;
        M2C_FIELD(entity, u8 *, 6) = 6;
        soundEffect(0x2290001, (s8 *)entity + 0x38);
        soundEffect(0x4020001, (s8 *)entity + 0x38);
        padVibSet0(1, 0);
        padVibSet1(5, 0xFA, 0);
    case 6:
        animResult = advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x188), M2C_FIELD(entity, s32 *, 0x18C), 0x400);
        M2C_FIELD(entity, u8 *, 6) = M2C_FIELD(entity, u8 *, 6) + animResult;
        break;
    case 7:
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30004;
        M2C_FIELD(entity, u8 *, 6) = 8;
        M2C_FIELD(entity, s16 *, 0x158) = 0x1E;
        if (M2C_FIELD(entity, s16 *, 0x156) < 0x96) {
            M2C_FIELD(entity, s16 *, 0x158) = 0x3C;
        }
        if (M2C_FIELD(entity, s16 *, 0x156) < 0x46) {
            M2C_FIELD(entity, u16 *, 0x158) = M2C_FIELD(entity, u16 *, 0x158) + 0x32;
        }
        if (M2C_FIELD(entity, s16 *, 0x156) < 0x1E) {
            M2C_FIELD(entity, u16 *, 0x158) = M2C_FIELD(entity, u16 *, 0x158) + 0x32;
        }
        if (M2C_FIELD(entity, s16 *, 0x156) == 0) {
            M2C_FIELD(entity, u16 *, 0x158) = M2C_FIELD(entity, u16 *, 0x158) + 100;
        }
    case 8:
        advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x188), M2C_FIELD(entity, s32 *, 0x18C), 0x10400);
        animResult = isActionInputPressed();
        recoveryTimer = M2C_FIELD(entity, u16 *, 0x158) - 1;
        recoveryTimer -= animResult * 5;
        M2C_FIELD(entity, s16 *, 0x158) = (s16)recoveryTimer;
        if ((s32)(recoveryTimer << 0x10) < 0) {
            M2C_FIELD(entity, u8 *, 6) = 9;
        }
        break;
    case 9:
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30001;
        M2C_FIELD(entity, u8 *, 6) = 10;
        M2C_FIELD(entity, u8 *, 0x1D3) = 0;
    case 10:
        animResult = advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x188), M2C_FIELD(entity, s32 *, 0x18C), 0x400);
        if (animResult == 0) {
            return;
        }
        M2C_FIELD(entity, u8 *, 6) = 11;
        M2C_FIELD(entity, s32 *, 0x14C) = 0x30006;
        return;
    case 11:
        animResult = advanceAnimationFrame(entity, M2C_FIELD(entity, s32 *, 0x108), M2C_FIELD(entity, s32 *, 0x17C), 0x10400);
        if (animResult != 0) {
            M2C_FIELD(entity, u8 *, 6) = 4;
        }
        break;
    default:
        break;
    }
}
