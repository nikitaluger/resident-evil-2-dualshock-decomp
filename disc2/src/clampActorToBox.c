typedef struct {
    u32 flags;       /* 0x00: bit 0x40 on the actor / bit 0x02 on the other skips the clamp */
    u8 pad04[0x34];
    s32 posX;        /* 0x38: world position */
    s32 posY;        /* 0x3C */
    s32 posZ;        /* 0x40 */
    u8 pad44[0x32];
    s16 dirY;        /* 0x76: facing angle */
    u8 pad78[0xC];
    s32 boxX;        /* 0x84: collision box centre */
    s32 boxY;        /* 0x88 */
    s32 boxZ;        /* 0x8C */
    u16 boxW;        /* 0x90: box width */
    u16 boxD;        /* 0x92: box depth */
} ActorBoxWork;

int abs(int arg0);

/** Keeps an actor inside another actor's collision box: when the actor's centre
 * is beyond the box on X and/or Z it is pulled back to the boundary by at most
 * Spd per call.  It does nothing when the actor's flag 0x40 or the other
 * actor's flag 0x02 is set, or when the actor is already inside the box. */
void clampActorToBox(ActorBoxWork *pActor, ActorBoxWork *pOther, u32 id, u32 speed) {
    s32 dx;
    s32 dz;
    s32 extentX;
    s32 extentZ;
    u32 outside;
    u32 stepX;
    u32 overshoot;

    if ((pActor->flags & 0x40) != 0) {
        return;
    }
    if ((pOther->flags & 2) != 0) {
        return;
    }
    dx = pOther->boxX - pActor->boxX;
    dz = pOther->boxZ - pActor->boxZ;
    extentZ = -(s32)(pActor->boxW >> 1);
    extentX = extentZ + pOther->boxW;
    extentZ += pOther->boxD;
    outside = (u32)(dx + extentX) > (u32)(extentX * 2);
    if ((u32)(dz + extentZ) > (u32)(extentZ * 2)) {
        outside |= 2;
    }
    if (outside == 0) {
        return;
    }
    if ((outside & 1) != 0) {
        stepX = speed;
        overshoot = abs(dx) - extentX;
        if (overshoot < speed) {
            stepX = overshoot;
        }
        dx = (dx < 0) ? stepX : -stepX;
        pActor->posX -= dx;
        pActor->boxX -= dx;
    }
    if ((outside & 2) != 0) {
        overshoot = abs(dz) - extentZ;
        if (overshoot < speed) {
            speed = overshoot;
        }
        dz = (dz < 0) ? speed : -speed;
        pActor->posZ -= dz;
        pActor->boxZ -= dz;
    }
}
