s32 Rnd(s16);
s32 espCall(s32, s32, void *, s32);
s32 gteLerpMatrixRot(void *, void *, void *, s32);
s32 Sca_ck_hit(void *, s32, s32, s32);
s32 scaCheckFloor(void *, s32, s32, s32);
void ApplyMatrixSV(void *, u16 *, void *);
void RotMatrix(u16 *, void *);
extern u32 *D_800CE330;

/**
 * Updates a bouncing part/projectile's motion and rotation. Initializes velocity from orientation,
 * applies gravity and floor/wall bounces, triggers impact sound, and steps a rotation fade timer.
 */
void updateBouncingPartPhysics(void *arg0, void *arg1) {
    u8 sp10[0x20];
    u16 sp30[3];
    u8 sp38[0x60];
    s16 temp_a0;
    s32 floorY;
    s32 flags;
    u16 temp_v1;
    void *rotBase;
    u32 *globalPtr;

    globalPtr = D_800CE330;
    if (*(s16 *)((s8 *)arg0 + 0x86) == 0) {
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x38);
        sp30[2] = 0;
        sp30[0] = 0;
        RotMatrix(sp30, sp10);
        sp30[0] = *(u16 *)((s8 *)arg0 + 0x3C);
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x3A);
        ApplyMatrixSV(sp10, sp30, (s8 *)arg0 + 0x38);
        *(s16 *)((s8 *)arg0 + 0x86) = 3;
        *(s8 *)((s8 *)arg0 + 0x7A) = 0xF;
    }
    if (*(s16 *)((s8 *)arg0 + 0x86) >= 2) {
        floorY = scaCheckFloor((s8 *)arg0 + 0x5C, 0x64, 0x2000, 1);
        *(s32 *)((s8 *)arg1 + 0x14) = *(s32 *)((s8 *)arg1 + 0x14) + (s16) *(u16 *)((s8 *)arg0 + 0x38);
        temp_v1 = *(u16 *)((s8 *)arg0 + 0x3A) + (s8) *(u8 *)((s8 *)arg0 + 0x79);
        *(u16 *)((s8 *)arg0 + 0x3A) = temp_v1;
        *(s32 *)((s8 *)arg1 + 0x18) = *(s32 *)((s8 *)arg1 + 0x18) + (s16) temp_v1;
        temp_a0 = (s16) *(u16 *)((s8 *)arg0 + 0x3C);
        *(s32 *)((s8 *)arg1 + 0x1C) = *(s32 *)((s8 *)arg1 + 0x1C) + temp_a0;
        if (floorY < *(s32 *)((s8 *)arg1 + 0x18)) {
            *(s16 *)((s8 *)arg0 + 0x86) = (s16) ((u16) *(s16 *)((s8 *)arg0 + 0x86) - 1);
            *(s32 *)((s8 *)arg1 + 0x18) = floorY;
            *(u16 *)((s8 *)arg0 + 0x3A) = (u16) (((-(s32)(s16) *(u16 *)((s8 *)arg0 + 0x3A)) << 16) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x3C) << 0x10) >> 0x12);
            espCall(((((u32) *globalPtr >> 0x13) & 0x18) << 0x10) | 0x7D0, Rnd(temp_a0) * 0x10, (s8 *)arg0 + 0x48, 0);
            flags = *(s32 *)((s8 *)arg0 + 0);
            if (flags & 0x10) {
                *(s32 *)((s8 *)arg0 + 0) = flags | 0x2000;
                *(s16 *)((s8 *)arg0 + 0x8C) = 0x1B58;
                *(s16 *)((s8 *)arg0 + 0x90) = 0x1B58;
                *(s16 *)((s8 *)arg0 + 0x8E) = 0;
                *(s16 *)((s8 *)arg0 + 0x86) = 1;
            }
            if (*(s16 *)((s8 *)arg0 + 0x86) == 1) {
                *(s32 *)((s8 *)arg1 + 0x18) = floorY;
                *(s32 *)((s8 *)arg0 + 0) = *(s32 *)((s8 *)arg0 + 0) & ~1;
            }
        }
        if (Sca_ck_hit((s8 *)arg0 + 0x5C, 0x64, 1 << (*(s32 *)((s8 *)arg0 + 0x60) / -1800), 0x2000) != 0) {
            s32 tneg;
            s32 tneg2;
            *(u16 *)((s8 *)arg0 + 0x38) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x38) << 0x10) >> 0x12);
            *(u16 *)((s8 *)arg0 + 0x3C) = (u16) ((s32) (*(u16 *)((s8 *)arg0 + 0x3C) << 0x10) >> 0x12);
            *(s16 *)((s8 *)arg0 + 0x38) = (tneg = -*(s16 *)((s8 *)arg0 + 0x38));
            *(s16 *)((s8 *)arg0 + 0x3C) = (tneg2 = -*(s16 *)((s8 *)arg0 + 0x3C));
        }
    }
    if (*(s8 *)((s8 *)arg0 + 0x7A) >= 0) {
        sp30[0] = *(u16 *)((s8 *)arg0 + 0x3E);
        sp30[1] = *(u16 *)((s8 *)arg0 + 0x40);
        sp30[2] = *(u16 *)((s8 *)arg0 + 0x42);
        RotMatrix(sp30, sp38);
        rotBase = (s8 *)arg0 + 0x48;
        gteLerpMatrixRot(rotBase, sp38, rotBase, 0x1000 - (*(s8 *)((s8 *)arg0 + 0x7A) << 8));
        *(s8 *)((s8 *)arg0 + 0x7A) = (s8) ((u8) *(s8 *)((s8 *)arg0 + 0x7A) - 1);
    }
}
