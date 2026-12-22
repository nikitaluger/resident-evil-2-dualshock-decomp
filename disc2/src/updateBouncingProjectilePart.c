/* identical to func_80028AD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 randByte(s16);
s32 espCall(s32, s32, void *, s32);
s32 interpolateRotationMatrix(void *, void *, void *, s32);
s32 checkScaCollision(void *, s32, s32, s32);
s32 scaCheckCollision(void *, s32, s32, s32);
void ApplyMatrix(void *, u16 *, void *);
void RotMatrix(u16 *, void *);
extern u32 *gCurrentActor;

/**
 * Updates a bouncing projectile/enemy part: initializes velocity from rotation,
 * moves it with gravity and collision bounces, spawns impact effects, and fades
 * its local transform over time.
 */
void updateBouncingProjectilePart(void *part, void *posWork) {
    u8 sp10[0x20];
    u16 sp30[3];
    u8 sp38[0x60];
    s16 temp_a0;
    s32 temp_v0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a0_2;
    u32 *temp_s3;

    temp_s3 = gCurrentActor;
    if (*(s16 *)((s8 *)part + 0x86) == 0) {
        sp30[1] = *(u16 *)((s8 *)part + 0x38);
        sp30[2] = 0;
        sp30[0] = 0;
        RotMatrix(sp30, sp10);
        sp30[0] = *(u16 *)((s8 *)part + 0x3C);
        sp30[1] = *(u16 *)((s8 *)part + 0x3A);
        ApplyMatrix(sp10, sp30, (s8 *)part + 0x38);
        *(s16 *)((s8 *)part + 0x86) = 3;
        *(s8 *)((s8 *)part + 0x7A) = 0xF;
    }
    if (*(s16 *)((s8 *)part + 0x86) >= 2) {
        temp_v0 = scaCheckCollision((s8 *)part + 0x5C, 0x64, 0x2000, 1);
        *(s32 *)((s8 *)posWork + 0x14) = *(s32 *)((s8 *)posWork + 0x14) + (s16) *(u16 *)((s8 *)part + 0x38);
        temp_v1 = *(u16 *)((s8 *)part + 0x3A) + (s8) *(u8 *)((s8 *)part + 0x79);
        *(u16 *)((s8 *)part + 0x3A) = temp_v1;
        *(s32 *)((s8 *)posWork + 0x18) = *(s32 *)((s8 *)posWork + 0x18) + (s16) temp_v1;
        temp_a0 = (s16) *(u16 *)((s8 *)part + 0x3C);
        *(s32 *)((s8 *)posWork + 0x1C) = *(s32 *)((s8 *)posWork + 0x1C) + temp_a0;
        if (temp_v0 < *(s32 *)((s8 *)posWork + 0x18)) {
            *(s16 *)((s8 *)part + 0x86) = (s16) ((u16) *(s16 *)((s8 *)part + 0x86) - 1);
            *(s32 *)((s8 *)posWork + 0x18) = temp_v0;
            *(u16 *)((s8 *)part + 0x3A) = (u16) (((-(s32)(s16) *(u16 *)((s8 *)part + 0x3A)) << 16) >> 0x12);
            *(u16 *)((s8 *)part + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)part + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)part + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)part + 0x3C) << 0x10) >> 0x12);
            espCall(((((u32) *temp_s3 >> 0x13) & 0x18) << 0x10) | 0x7D0, randByte(temp_a0) * 0x10, (s8 *)part + 0x48, 0);
            temp_v1_2 = *(s32 *)((s8 *)part + 0);
            if (temp_v1_2 & 0x10) {
                *(s32 *)((s8 *)part + 0) = temp_v1_2 | 0x2000;
                *(s16 *)((s8 *)part + 0x8C) = 0x1B58;
                *(s16 *)((s8 *)part + 0x90) = 0x1B58;
                *(s16 *)((s8 *)part + 0x8E) = 0;
                *(s16 *)((s8 *)part + 0x86) = 1;
            }
            if (*(s16 *)((s8 *)part + 0x86) == 1) {
                *(s32 *)((s8 *)posWork + 0x18) = temp_v0;
                *(s32 *)((s8 *)part + 0) = *(s32 *)((s8 *)part + 0) & ~1;
            }
        }
        if (checkScaCollision((s8 *)part + 0x5C, 0x64, 1 << (*(s32 *)((s8 *)part + 0x60) / -1800), 0x2000) != 0) {
            s32 tneg;
            s32 tneg2;
            *(u16 *)((s8 *)part + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)part + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)part + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)part + 0x3C) << 0x10) >> 0x12);
            *(s16 *)((s8 *)part + 0x38) = (tneg = -*(s16 *)((s8 *)part + 0x38));
            *(s16 *)((s8 *)part + 0x3C) = (tneg2 = -*(s16 *)((s8 *)part + 0x3C));
        }
    }
    if (*(s8 *)((s8 *)part + 0x7A) >= 0) {
        sp30[0] = *(u16 *)((s8 *)part + 0x3E);
        sp30[1] = *(u16 *)((s8 *)part + 0x40);
        sp30[2] = *(u16 *)((s8 *)part + 0x42);
        RotMatrix(sp30, sp38);
        temp_a0_2 = (s8 *)part + 0x48;
        interpolateRotationMatrix(temp_a0_2, sp38, temp_a0_2, 0x1000 - (*(s8 *)((s8 *)part + 0x7A) << 8));
        *(s8 *)((s8 *)part + 0x7A) = (s8) ((u8) *(s8 *)((s8 *)part + 0x7A) - 1);
    }
}
