/* identical to func_80051E74 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK moveActorByVelocity(void *, s32);
s32 getDirectionAngle(s32, s32, s32, s32);
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct { void *value; } gCurrentActor;
extern void *gCurSceAot;

/* Handles scenario AOT interaction/movement. */ s32 handleSceAotInteraction(void *pActor) {
    s32 temp_v0;
    u16 temp_a0;
    u8 temp_a1;
    void *temp_arg0;

    temp_a1 = M2C_FIELD(gCurrentActor.value, u8 *, 0x1D3);
    if (!(temp_a1 & 0x80)) {
        temp_arg0 = pActor;
        temp_a0 = M2C_FIELD(gCurrentActor.value, u16 *, 0x154);
        if (temp_a0 & 2) {
            M2C_FIELD(gCurrentActor.value, u16 *, 0x154) = (u16) (temp_a0 & 0xFFFD);
        } else {
            M2C_FIELD(gCurrentActor.value, u8 *, 0x1D3) = (u8) (temp_a1 | 0x80);
            M2C_FIELD(gCurrentActor.value, u16 *, 0x156) = (u16) (M2C_FIELD(gCurrentActor.value, u16 *, 0x156) - M2C_FIELD(temp_arg0, u16 *, 2));
            if ((s16) M2C_FIELD(gCurrentActor.value, u16 *, 0x156) < 0) {
                if (M2C_FIELD(gCurrentActor.value, u8 *, 4) != 3) {
                    M2C_FIELD(gCurrentActor.value, u8 *, 4) = 3U;
                    M2C_FIELD(gCurrentActor.value, s8 *, 5) = 0;
                    M2C_FIELD(gCurrentActor.value, s8 *, 6) = 0;
                    M2C_FIELD(gCurrentActor.value, s8 *, 7) = 0;
                }
            } else {
                M2C_FIELD(gCurrentActor.value, u8 *, 4) = 2U;
                M2C_FIELD(gCurrentActor.value, s8 *, 5) = (s8) M2C_FIELD(temp_arg0, u16 *, 0);
                M2C_FIELD(gCurrentActor.value, s8 *, 6) = 0;
                M2C_FIELD(gCurrentActor.value, s8 *, 7) = 0;
                temp_v0 = getDirectionAngle(M2C_FIELD(gCurSceAot, s16 *, 4) + ((u16) M2C_FIELD(gCurSceAot, u16 *, 8) >> 1), M2C_FIELD(gCurSceAot, s16 *, 6) + ((u16) M2C_FIELD(gCurSceAot, u16 *, 0xA) >> 1), M2C_FIELD(gCurrentActor.value, s32 *, 0x38), M2C_FIELD(gCurrentActor.value, s32 *, 0x40)) - M2C_FIELD(gCurrentActor.value, s16 *, 0x76);
                M2C_FIELD(gCurrentActor.value, s16 *, 0x144) = 0xC8;
                moveActorByVelocity(gCurrentActor.value, temp_v0);
                padVibSet0(4, 0);
                padVibSet1(0xA, 0x96, 0);
            }
        }
    }
    return 1;
}
