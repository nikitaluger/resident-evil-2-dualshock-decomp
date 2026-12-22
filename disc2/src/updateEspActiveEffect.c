typedef struct {
    u8 pad0[2];
    u8 routine;      /* 0x02: index into gEspRoutineTable */
    u16 width;       /* 0x04 */
    u16 height;      /* 0x06 */
    u8 pad8[0x13];
    s8 age;          /* 0x1B: frames alive */
    u8 pad1C[2];
    u8 flags;        /* 0x1E */
    u8 pad1F[0x15];
    s16 posX;        /* 0x34 */
    s16 posY;        /* 0x36 */
    s16 posZ;        /* 0x38 */
} EspWork;

extern EspWork *gEspWork;
extern void (*gEspRoutineTable[])();
extern u8 gPlayerDamageCnt[];
extern s16 gPlayerDamageFlag;
extern s8 gEspHitTimer;
extern u8 gEspHitFlags[];

s32 checkEntityHit(s32 *arg0, s32 arg1, s32 arg2);
void padVibSet0(s32 arg0, s32 arg1);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Updates the active ESP effect.  It tests the effect position against entities;
 * on a hit it applies the impact response (screen/rumble globals and sound) and
 * dispatches the effect's per-type routine.  Without a hit it animates the
 * effect by growing its width (until it is 20 frames old) and its height.
 */
void updateEspActiveEffect(void) {
    s32 pos[3];
    s32 width;
    s32 framePad; /* kept so the stack frame keeps its layout */
    u8 *pEntity;
    EspWork *p;

    pos[0] = gEspWork->posX;
    pos[1] = gEspWork->posY;
    pos[2] = gEspWork->posZ;
    pEntity = (u8 *) checkEntityHit(pos, 0x320, 0x14);
    if (pEntity != NULL) {
        if (pEntity[8] < 0x10) {
            if (gEspWork->flags & 8) {
                gPlayerDamageFlag = 0x1518;
                gEspHitTimer = 0x1E;
                gPlayerDamageCnt[0] |= 0x80;
            }
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else if (gEspWork->flags & 8) {
            gEspHitFlags[0] |= 1;
        }
        gEspRoutineTable[gEspWork->routine]();
        return;
    }
    p = gEspWork;
    if (p->age < 0x14) {
        width = p->width;
        p->age = *(volatile u8 *) &p->age + 1;
        p->width = width + ((width & 0xFFFF) * 0x26) / 1000;
    } else {
        p->width = p->width;
    }
    {
        u16 curHeight;
        s32 height32;
        curHeight = gEspWork->height;
        height32 = curHeight;
        gEspWork->height = curHeight + height32 / 200;
    }
}
