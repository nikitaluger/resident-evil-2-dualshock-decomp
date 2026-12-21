typedef struct {
    /* 0x00 */ u8 state0;
    /* 0x01 */ u8 state1;
    /* 0x02 */ u8 routine;      /* index into gEspRoutines */
    /* 0x03 */ u8 nextRoutine;  /* index into gEspRoutines */
    /* 0x04 */ u8 pad04[0x10];
    /* 0x14 */ u8 *lastFloorY;  /* floor height seen on the previous frame */
    /* 0x18 */ s16 timer;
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
extern void (*gEspRoutines[])(void *);
extern u8 gIdentityMatrix[];

extern s32 spawnEspEffect(s32, s32, void *, void *);
extern s32 scaCheckFloor(s32 *, s32, s32, s32);
extern s32 scaCheckWaterHeight(short, short);

/**
 * Per-frame terrain check for the current ESP effect (gEspCurrent). When the effect is
 * below a water surface it spawns a splash effect and resets the effect's routine
 * state; otherwise it probes the floor and dispatches to the routine selected by the
 * effect's routine bytes, caching the last floor height when nothing was hit.
 */
void updateEspCurrentGround(void) {
    s32 pos[3];
    s32 height;
    EspWork *cur;
    EspWork *curReset;
    EspWork *curType;
    s32 routineIndex;

    height = scaCheckWaterHeight(gEspCurrent->posX, gEspCurrent->posZ);
    if ((height != 0) && (height < gEspCurrent->posY)) {
        spawnEspEffect(gEspCurrent->effectId | 0x1A010000, 0, &gIdentityMatrix, &gEspCurrent->posX);
        curReset = gEspCurrent;
        curReset->state1 = 0;
        curReset->state0 = 0;
        curType = gEspCurrent;
        curReset->timer = 0;
        if (curType->effectType == 0x1D) {
            gEspRoutines[curType->routine](curType);
        }
        return;
    }

    pos[0] = gEspCurrent->posX;
    pos[1] = gEspCurrent->posY;
    pos[2] = gEspCurrent->posZ;
    height = scaCheckFloor(pos, 2, 0x2000, 0);
    if (height < pos[1]) {
        gEspRoutines[gEspCurrent->routine]((void *)height);
        return;
    }
    if (gScaCollisionFlags != 0) {
        cur = gEspCurrent;
        if ((void *)height != cur->lastFloorY) {
            routineIndex = cur->routine;
        } else {
            routineIndex = cur->nextRoutine;
        }
        gEspRoutines[routineIndex]((void *)height);
        return;
    }
    gEspCurrent->lastFloorY = (u8 *)height;
}
