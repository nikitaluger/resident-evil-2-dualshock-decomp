typedef struct Work {
    s16 v[4];
    u8 a;
    u8 b;
    u8 pad[6];
} Work;

#define F8(e, o)  (*(u8 *)((u8 *)(e) + (o)))
#define FS8(e, o) (*(s8 *)((u8 *)(e) + (o)))
#define F16(e, o) (*(u16 *)((u8 *)(e) + (o)))
#define F32(e, o) (*(s32 *)((u8 *)(e) + (o)))

s32 Rnd(void);
void setEntityBonePosition(u8 *, u32, u32, u32);
s32 espCall(s32, s32, s16 *, s16 *);
u32 updateMotionSequence(u8 *, u32, u32, u32);

/**
 * Per-frame update of an enemy's motion sequence. It initialises the motion state on first entry,
 * advances the sequence and frame counters, applies the motion to the enemy's position, and spawns ESP
 * effects on specific motion frames.
 */
void updateEnemyMotion(u8 *pEnemy) {
    Work w;
    s32 state;
    s32 espId;
    s32 motionNo;

    do {
        w.a = 0xF;
        w.b = 0x11;
    } while (0);
    state = F8(pEnemy, 6);
    if (state == 1) goto body;
    if (state < 2 && state == 0) {
        F32(pEnemy, 0x14C) = 0xF000D;
        F8(pEnemy, 6) = 1;
        F16(pEnemy, 0x158) = 0x800;
        FS8(pEnemy, 0x16A) = 6;
        FS8(pEnemy, 0x16B) = 6;
        F8(pEnemy, 0x1C0) |= 1;
    } else {
        return;
    }
body:
    if (FS8(pEnemy, 0x16A) != 0) {
        FS8(pEnemy, 0x16A)--;
        F32(pEnemy, 0x3C) += 0x32;
    }
    if (FS8(pEnemy, 0x16A) == 0) {
        if (FS8(pEnemy, 0x16B) != 0) {
            FS8(pEnemy, 0x16B)--;
            F32(pEnemy, 0x3C) -= 0x32;
        }
    }
    F16(pEnemy, 0x76) += F16(pEnemy, 0x158);
    setEntityBonePosition(pEnemy, F32(pEnemy, 0x188), F32(pEnemy, 0x18C), 0);
    F16(pEnemy, 0x76) -= F16(pEnemy, 0x158);
    F8(pEnemy, 6) += updateMotionSequence(pEnemy, F32(pEnemy, 0x188), F32(pEnemy, 0x18C), 0x100);
    motionNo = F8(pEnemy, 0x14D);
    if ((u32)(motionNo - 0x29) < 0x3A && (motionNo & 1) == 0) {
        u8 *p1;
        p1 = *(u8 **)(pEnemy + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        espId = Rnd() * 8 + 0x400;
        espCall(espId, Rnd() * 0x10, (s16 *)(p1 + 0x5A8), w.v);
    }
    if ((u32)(F8(pEnemy, 0x14D) - 0x64) < 5) {
        u8 *p2;
        u8 *p3;
        u8 *p4;
        u8 *p5;
        p2 = *(u8 **)(pEnemy + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        espCall(0x1000, Rnd() * 0x10, (s16 *)(p2 + 0x5A8), w.v);
        p3 = *(u8 **)(pEnemy + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        espCall(0x1400, Rnd() * 0x10, (s16 *)(p3 + 0x5A8), w.v);
        p4 = *(u8 **)(pEnemy + 0x198);
        F32(p4, 0x5F8) = 0x40;
        F32(p4, 0x5FC) = 0x202030;
        F32(p4, 0x560) |= 0x80;
        p5 = *(u8 **)(pEnemy + 0x198);
        F32(p5, 0x98) = 0x80;
        F32(p5, 0x9C) = 0x101030;
        F32(p5, 0) |= 0x80;
    }
}
