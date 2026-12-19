typedef struct {
    /* 0x00 */ u8 state0;
    /* 0x01 */ u8 state1;
    /* 0x02 */ u8 routine;      /* index into gEspRoutines */
    /* 0x03 */ u8 nextRoutine;  /* index into gEspRoutines */
    /* 0x04 */ u8 pad04[4];
    /* 0x08 */ u8 accelX;
    /* 0x09 */ u8 pad09[3];
    /* 0x0C */ s16 speedX;
    /* 0x0E */ u8 pad0E[6];
    /* 0x14 */ u8 *lastFloorY;  /* floor height seen on the previous frame */
    /* 0x18 */ s16 flags18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ u8 effectType;
    /* 0x1D */ u8 pad1D[0x17];
    /* 0x34 */ s16 posX;
    /* 0x36 */ s16 posY;
    /* 0x38 */ s16 posZ;
    /* 0x3A */ u16 effectId;
} EspWork;

extern EspWork *gEspCurrent;
extern s32 gScaCollisionFlags;
extern void (*gEspRoutines[])(void);

extern s32 scaCheckFloor(s32 *, s32, s32, s32);
extern s32 scaCheckWaterHeight(short, short);

/**
 * Per-frame ground/speed update for the current ESP effect (gEspCurrent). It clears the
 * effect's state when it dips under a water surface, cancels a negative horizontal
 * speed, then probes the floor 900 units below the effect and dispatches to the
 * routine chosen by its routine bytes; the probed floor height is cached for next frame.
 */
void updateEspCurrentGroundSpeed(void) {
    s32 pos[3];
    s32 ground;
    s32 posY;
    u8 routineIndex;
    EspWork *cur;

    ground = scaCheckWaterHeight(gEspCurrent->posX, gEspCurrent->posZ);
    if ((ground != 0) && (ground < gEspCurrent->posY)) {
        cur = gEspCurrent;
        cur->state0 = 0;
        cur->flags18 = 0;
    }
    cur = gEspCurrent;
    if (cur->speedX < 0) {
        cur->accelX = 0;
        cur->speedX = 0;
    }
    cur = gEspCurrent;
    pos[0] = cur->posX;
    pos[1] = cur->posY - 900;
    pos[2] = cur->posZ;
    ground = scaCheckFloor(pos, 2, 0x2000, 0);
    posY = pos[1] + 900;
    pos[1] = posY;
    if (ground < posY) {
        gEspRoutines[gEspCurrent->routine]();
        return;
    }
    if (gScaCollisionFlags != 0) {
        routineIndex = (ground != (s32) gEspCurrent->lastFloorY) ? gEspCurrent->routine : gEspCurrent->nextRoutine;
        gEspRoutines[routineIndex]();
    }
    gEspCurrent->lastFloorY = (u8 *) ground;
}
