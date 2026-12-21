/* identical to func_80061594 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0x154 - 8];
    u16 f154;
    u8 pad2[0x1B4 - 0x156];
    void *f1B4;
    u8 pad3[0x22A - 0x1B8];
    u8 f22A;
} SA;

typedef struct {
    u32 f0;
    u8 pad1[0x10E - 4];
    u16 f10E;
    u8 pad2[0x156 - 0x110];
    s16 f156;
} SB;

extern SB *gNearestEnemy;
extern u16 gNearestEnemyDist;

/** If this enemy has no active target-selection lock, pick the nearest enemy as a target when it is in range or meets the alternate active-flag condition, and set the routine/flags accordingly. */
void enemyAiTargetNearestEnemy(SA *self) {
    SB *nearest;
    u16 dist;

    nearest = gNearestEnemy;
    dist = gNearestEnemyDist;
    if ((self->f22A == 0) && (nearest != NULL) && (nearest->f156 >= 0)) {
        if (!(nearest->f10E & 0x2000) && (dist < 0x9C4U)) {
            self->f4 = 0x501;
            self->f1B4 = nearest;
            self->f154 = (self->f154 & 0x1FFF) | 0x4000;
        } else if ((nearest->f156 >= 0) && (nearest->f10E & 1) && (nearest->f0 & 0x04000000)) {
            self->f4 = 0x501;
            self->f1B4 = nearest;
            self->f154 = (self->f154 & 0x1FFF) | 0x2000;
        }
    }
}
