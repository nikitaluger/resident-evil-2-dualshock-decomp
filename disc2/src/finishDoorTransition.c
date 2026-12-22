/* The entity motion work driven during a door transition.  Only the fields
 * this phase touches are named; callbackA/callbackB bracket the part transform. */
typedef struct MotionWork {
    u32 flags;                 /* 0x00: part-transform flags */
    u8 pad4[0x34];
    s16 posX;                  /* 0x38: entity position */
    s16 posY;                  /* 0x3A */
    s16 posZ;                  /* 0x3C */
    u8 pad3E[0x198 - 0x3E];
    s32 parts;                 /* 0x198: joint-part records */
    u8 pad19C[0x204 - 0x19C];
    void (*callbackA)(void *);  /* 0x204: called before the part transform */
    void (*callbackB)(void *);  /* 0x208: called after the part transform */
} MotionWork;

extern MotionWork *gMotionWork;
extern void *gCurrentActor;
extern s32 gDoorExMode;
extern DoorWork g_doorWork;
extern DoorExLine gDoorLines[];
extern u8 gSysFlag[];

void fadeSet(s32, s32, s32, s32);
s32 transformEntityParts(MotionWork *, s32, u32, void *);
void taskSleep(s32);
void initDoorTransitionWork(void);
void clearBitFlag(s32, u32);
void bgSetMode(s32, s32);
void stopFade(s32);

/**
 * Final phase of a door transition.  While the door frame counter is live it
 * advances the current entity's parts, calling its two motion callbacks
 * around the part transform, and sleeps a frame each iteration.  When the
 * counter expires it either completes a normal door opening (clears the door
 * and zapping system flags and switches display mode) or sets up the Door EX
 * clear-time text lines.
 */
void finishDoorTransition(void) {
    MotionWork *work;
    DoorWork *door;
    u8 *sysWork;

    door = &g_doorWork;
    work = gMotionWork;
    gCurrentActor = work;
    while (door->cnt != 0) {
        if (door->cnt == 0xF) {
            fadeSet(0x200, 0x800, 7, 3);
        }
        if (work->callbackA != NULL) {
            work->callbackA(work);
        }
        transformEntityParts(work, (s32) work->parts, work->flags, &work->posX);
        if (work->callbackB != NULL) {
            work->callbackB(work);
        }
        taskSleep(1);
        door->cnt--;
    }
    if ((door->flg & 0x40) != 0) {
        initDoorTransitionWork();
        sysWork = (u8 *) &gSysFlag;
        *(s32 *) sysWork &= ~0x02000000;
        clearBitFlag((s32) (sysWork + 0x4EB8), 0x3F);
        door->rno = 4;
        gDoorExMode ^= 0xFF;
        bgSetMode(2, 0);
    } else {
        gDoorLines[0].X = 0x36;
        gDoorLines[0].Y = 0x5F;
        gDoorLines[0].Cnt = 0x15;
        gDoorLines[1].X = 0x26;
        gDoorLines[1].Y = 0x7B;
        gDoorLines[0].Idx = 0;
        gDoorLines[1].Idx = 0;
        gDoorLines[1].Cnt = 0x1F;
        bgSetMode(1, 0);
    }
    stopFade(3);
}
