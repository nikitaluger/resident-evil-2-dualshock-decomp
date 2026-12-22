/* identical to func_8003D5F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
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
void evalActorMotion(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 randByte(void);
s32 espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 findNearestEnemy(void *arg0, s32 arg1, s32 arg2);
void playFootstepSound(s32 arg0, s32 arg1, void *arg2);
extern u8 D_80010EEC[];
extern s32 gGameStatusFlag[];

/**
 * Updates the player's backward-walk state: selects the back-walk motion, toggles a defensive
 * animation variant when needed, advances animation, triggers footstep/splash ESP effects in shallow
 * water, and damps forward speed near floor height limits.
 */
void updatePlayerBackwardWalk(void *arg0, s32 arg1, s32 arg2) {
    u32 savedFrame;
    u8 motionId;
    s16 speedX;
    u8 savedMotionFrame;
    s32 shouldReadyWeapon;
    s8 *parts;
    u8 backWalkMotions[3] = {0, 9, 9};
    s16 splashOffset[3];
    s32 *statusFlags;
    u32 *motionFlags;

    switch (M2C_FIELD(arg0, u8 *, 6)) {
    case 0:
        motionId = backWalkMotions[M2C_FIELD(arg0, s8 *, 0x151)];
        M2C_FIELD(arg0, u8 *, 6) = 1;
        M2C_FIELD(arg0, s32 *, 0x14C) = motionId + 0x70000;
        statusFlags = &gGameStatusFlag;
        *statusFlags &= ~0x80;
        *statusFlags &= ~0x40;
        M2C_FIELD(arg0, u8 *, 0x16A) = 0;
        M2C_FIELD(arg0, s8 *, 0x16B) = 0;
        M2C_FIELD(statusFlags, u16 *, 0x1E) |= 2;
    case 1:
        if ((M2C_FIELD(arg0, s8 *, 0x16B) == 0) && (M2C_FIELD(arg0, s8 *, 0x151) == 0)) {
            shouldReadyWeapon = findNearestEnemy(arg0, 0x1388, 0x320);
            if (shouldReadyWeapon != 0) {
                if (M2C_FIELD(arg0, s8 *, 0x16A) == 0) {
                    savedMotionFrame = M2C_FIELD(arg0, u8 *, 0x14D);
                    M2C_FIELD(arg0, u8 *, 0x14C) = 1;
                    M2C_FIELD(arg0, u8 *, 0x16A) = 1;
                    M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                    M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                    evalActorMotion(arg0, arg1, arg2, 0);
                    M2C_FIELD(arg0, u8 *, 0x14D) = savedMotionFrame;
                    evalActorMotion(arg0, arg1, arg2, 0);
                }
            } else if (M2C_FIELD(arg0, s8 *, 0x16A) != 0) {
                savedFrame = M2C_FIELD(arg0, u8 *, 0x14D);
                M2C_FIELD(arg0, u8 *, 0x14C) = 0;
                M2C_FIELD(arg0, u8 *, 0x16A) = 0;
                M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                savedMotionFrame = (u8)(savedFrame / 7) * 7;
                evalActorMotion(arg0, arg1, arg2, 0);
                M2C_FIELD(arg0, u8 *, 0x14D) = savedMotionFrame;
                evalActorMotion(arg0, arg1, arg2, 0);
            }
            M2C_FIELD(arg0, s8 *, 0x16B) = 0xF;
        }
        M2C_FIELD(arg0, s8 *, 0x16B) = M2C_FIELD(arg0, s8 *, 0x16B) - 1;
        evalActorMotion(arg0, arg1, arg2, 0);
        advanceAnimationFrame(arg0, arg1, arg2, 0x200);
        motionFlags = (u32 *)M2C_FIELD(arg0, s32 *, 0x178);
        if ((*motionFlags & 0x4000) != 0) {
            playFootstepSound(0, (((*motionFlags & 0x2000)) >> 0xD) * 3 + 4, arg0);
            gActorClimbFlag[0] |= 2;
        }
        if ((M2C_FIELD(arg0, s16 *, 0x10C) != 0) && ((M2C_FIELD(arg0, u8 *, 0x14D) & 1) != 0)) {
            parts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            splashOffset[0] = 0;
            splashOffset[1] = 0x12C;
            splashOffset[2] = 0;
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(parts, s32 *, 0x7C4) + 0x12C)) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), parts + 0x7AC, splashOffset);
            }
            parts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(parts, s32 *, 0x9C8) + 0x12C)) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), parts + 0x9B0, splashOffset);
            }
        }
        break;
    }
    if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(arg0, s16 *, 0x1C2) - 0x1F4)) {
        speedX = M2C_FIELD(arg0, s16 *, 0x144);
        M2C_FIELD(arg0, s16 *, 0x144) = speedX - speedX / 3;
    }
    moveActorByVelocity(arg0, 0);
}
