s32 isFacingAwayFrom(void *arg0, void *arg1);
s32 turnTowardPoint(void *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 stepTurnTowardAngle(void *arg0, s16 arg1, s32 arg2);
s32 randByte();
s32 tryPlayerLedgeClimbOrDrop(void *arg0);
extern u8 gPlayerWork[];

typedef struct {
    char pad0[0x4];
    s32 actionState;      /* 0x004: action id consumed by the AI dispatcher */
    char pad8[0x6E];
    u16 facingAngle;      /* 0x076: actor facing, 12-bit angle */
    char pad78[0x98];
    s32 flags;            /* 0x110: bit 0 = turn/glance behaviour enabled */
    char pad114[0xB0];
    s16 targetX;          /* 0x1C4: point to turn toward */
    s16 targetZ;          /* 0x1C6 */
    char pad1C8[0x54];
    u16 turnFlags;        /* 0x21C: bit 0x1000 = turning to a glance angle */
    u16 aimDist;          /* 0x21E: distance to the aim point, picks the action */
    s16 glanceAngle;      /* 0x220: angle to turn toward while glancing */
    char pad222[0x2];
    u16 turnTimer;        /* 0x224: frames left in the glance turn */
} EnemyAiWork;

/**
 * Per-frame enemy AI for a humanoid actor.  While the turn behaviour is enabled
 * (flags bit 0) it counts a timer; every 61 frames it picks a random glance
 * angle, turns toward it over 30 frames with stepTurnTowardAngle, then clears
 * the turn flag.  When not turning it chooses an action from the distance to the
 * aim point: very close -> 0xB01 (attack), very far -> 0x201 (idle), mid-range ->
 * 0x301 when the player is in mode 2 and facing this actor.  Otherwise it turns
 * toward its target point and runs the shared ledge climb/drop check.
 */
void enemyAiTurnAndDecide(EnemyAiWork *self) {
    s32 rnd;
    s32 angleOffset;
    u16 timer;
    u16 timer2;
    u16 dist;

    if (self->flags & 1) {
        if (!(self->turnFlags & 0x1000)) {
            timer = self->turnTimer + 1;
            self->turnTimer = timer;
            if ((s16)timer >= 0x3D) {
                self->turnFlags = self->turnFlags | 0x1000;
                rnd = randByte();
                angleOffset = (((rnd >> (randByte() & 3)) & 1) << 8) - 0x880;
                self->turnTimer = 0x1E;
                self->glanceAngle = (s16)(self->facingAngle - angleOffset);
                return;
            }
        }
    }
    if (!(self->flags & 1)) {
        if (!(self->turnFlags & 0x1000)) {
            self->turnTimer = 0;
        }
    }
    if (self->turnFlags & 0x1000) {
        if ((s16)self->turnTimer != 0) {
            stepTurnTowardAngle(self, self->glanceAngle, 0x28);
            timer2 = self->turnTimer - 1;
            self->turnTimer = timer2;
            if ((timer2 << 0x10) == 0) {
                self->turnFlags = self->turnFlags & 0xEFFF;
            }
            return;
        }
    }
    dist = self->aimDist;
    if (dist < 0x12C) {
        self->actionState = 0xB01;
        return;
    }
    if (dist >= 0x1389) {
        self->actionState = 0x201;
        return;
    }
    if (dist < 0x7D0) {
        if ((gPlayerWork[5] == 2) && (isFacingAwayFrom(self, gPlayerWork) == 0)) {
            self->actionState = 0x301;
            return;
        }
    }
    turnTowardPoint(self, self->targetX, self->targetZ, 0x28);
    tryPlayerLedgeClimbOrDrop(self);
}
