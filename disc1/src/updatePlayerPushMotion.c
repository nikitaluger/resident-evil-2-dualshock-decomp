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

void moveByFacingXZ(void *arg0, s32 arg1);
s32 isStruggleInputTriggered(void);
s32 updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void stageSoundEffect(u32 arg0, void *arg1);

/**
 * Runs a player movement state machine that advances forward, handles collision impact, then plays a
 * timed recovery sequence before returning to idle.
 */
void updatePlayerPushMotion(void *arg0) {
    s32 res;
    s16 spd_new;
    s32 timer0_new;

    switch (M2C_FIELD(arg0, u8 *, 6)) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30002;
        M2C_FIELD(arg0, u8 *, 6) = 1;
        M2C_FIELD(arg0, s16 *, 0x144) = -800;
        M2C_FIELD(arg0, s16 *, 0x146) = 0;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
        M2C_FIELD(arg0, u8 *, 0x1D3) |= 0x80;
        M2C_FIELD(arg0, u8 *, 0x1C0) |= 0x12;
        stageSoundEffect(0x4010001, (s8 *)arg0 + 0x38);
        M2C_FIELD(arg0, s32 *, 0) &= ~4;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x14E) == 0) {
            M2C_FIELD(arg0, u8 *, 6) = 2;
        }
        moveByFacingXZ(arg0, 0);
        updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x188), M2C_FIELD(arg0, s32 *, 0x18C), 0x400);
        M2C_FIELD(arg0, u16 *, 0x144) = M2C_FIELD(arg0, u16 *, 0x144) + 0x96;
        if ((M2C_FIELD(arg0, s32 *, 0x110) & 1) != 0) {
            M2C_FIELD(arg0, u8 *, 6) = 5;
        }
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30003;
        M2C_FIELD(arg0, u8 *, 6) = 3;
        stageSoundEffect(0x22A0001, (s8 *)arg0 + 0x38);
    case 3:
        moveByFacingXZ(arg0, 0);
        res = updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x188), M2C_FIELD(arg0, s32 *, 0x18C), 0x400);
        M2C_FIELD(arg0, u8 *, 6) = M2C_FIELD(arg0, u8 *, 6) + res;
        spd_new = (s16)(M2C_FIELD(arg0, u16 *, 0x144) + 0xF);
        M2C_FIELD(arg0, s16 *, 0x144) = spd_new;
        if (0 < (s32)((u32)spd_new << 0x10)) {
            M2C_FIELD(arg0, s16 *, 0x144) = 0;
        }
        break;
    case 4:
        M2C_FIELD(arg0, s32 *, 4) = 1;
        M2C_FIELD(arg0, u8 *, 0x1D3) = 0;
        M2C_FIELD(arg0, u8 *, 0x1C0) &= 0xED;
        return;
    case 5:
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30000;
        M2C_FIELD(arg0, u8 *, 6) = 6;
        stageSoundEffect(0x2290001, (s8 *)arg0 + 0x38);
        stageSoundEffect(0x4020001, (s8 *)arg0 + 0x38);
        padVibSet0(1, 0);
        padVibSet1(5, 0xFA, 0);
    case 6:
        res = updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x188), M2C_FIELD(arg0, s32 *, 0x18C), 0x400);
        M2C_FIELD(arg0, u8 *, 6) = M2C_FIELD(arg0, u8 *, 6) + res;
        break;
    case 7:
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30004;
        M2C_FIELD(arg0, u8 *, 6) = 8;
        M2C_FIELD(arg0, s16 *, 0x158) = 0x1E;
        if (M2C_FIELD(arg0, s16 *, 0x156) < 0x96) {
            M2C_FIELD(arg0, s16 *, 0x158) = 0x3C;
        }
        if (M2C_FIELD(arg0, s16 *, 0x156) < 0x46) {
            M2C_FIELD(arg0, u16 *, 0x158) = M2C_FIELD(arg0, u16 *, 0x158) + 0x32;
        }
        if (M2C_FIELD(arg0, s16 *, 0x156) < 0x1E) {
            M2C_FIELD(arg0, u16 *, 0x158) = M2C_FIELD(arg0, u16 *, 0x158) + 0x32;
        }
        if (M2C_FIELD(arg0, s16 *, 0x156) == 0) {
            M2C_FIELD(arg0, u16 *, 0x158) = M2C_FIELD(arg0, u16 *, 0x158) + 100;
        }
    case 8:
        updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x188), M2C_FIELD(arg0, s32 *, 0x18C), 0x10400);
        res = isStruggleInputTriggered();
        timer0_new = M2C_FIELD(arg0, u16 *, 0x158) - 1;
        timer0_new -= res * 5;
        M2C_FIELD(arg0, s16 *, 0x158) = (s16)timer0_new;
        if ((s32)(timer0_new << 0x10) < 0) {
            M2C_FIELD(arg0, u8 *, 6) = 9;
        }
        break;
    case 9:
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30001;
        M2C_FIELD(arg0, u8 *, 6) = 10;
        M2C_FIELD(arg0, u8 *, 0x1D3) = 0;
    case 10:
        res = updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x188), M2C_FIELD(arg0, s32 *, 0x18C), 0x400);
        if (res == 0) {
            return;
        }
        M2C_FIELD(arg0, u8 *, 6) = 11;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30006;
        return;
    case 11:
        res = updateMotionSequence(arg0, M2C_FIELD(arg0, s32 *, 0x108), M2C_FIELD(arg0, s32 *, 0x17C), 0x10400);
        if (res != 0) {
            M2C_FIELD(arg0, u8 *, 6) = 4;
        }
        break;
    default:
        break;
    }
}
