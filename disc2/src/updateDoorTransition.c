typedef struct MotionWork {
    s32 flags;         /* 0x00: part-transform flags */
    u8 pad4[0x14C - 4];
    s32 seqOffset;     /* 0x14C: offset added to the sequence pointer */
    u8 pad150[0x180 - 0x150];
    s32 kan;           /* 0x180: animation data for advanceAnimationFrame */
    s32 seq;           /* 0x184: animation sequence */
    u8 pad188[0x198 - 0x188];
    s32 parts;         /* 0x198: joint-part records */
    u8 pad19C[0x204 - 0x19C];
    void (*callbackA)(void *);   /* 0x204 */
    void (*callbackB)(void *);   /* 0x208 */
} MotionWork;

extern void *gCurrentActor;
extern MotionWork *gMotionWork;
extern u8 gDoorTransitionCnt;
extern DoorWork g_doorWork;

s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void transformEntityParts(void *arg0, s32 arg1, s32 arg2, void *arg3);
void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void taskSleep(s32 arg0);
void updateCameraOrbitView(void);

/** Runs the door-transition animation: while the transition counter is live it
 *  advances the entity's animation frame, drives the two fade effects, updates
 *  the camera, calls the motion callbacks, transforms the entity's parts and
 *  sleeps a frame; the counter is then reset for the next transition. */
void updateDoorTransition(void) {
    MotionWork *work;
    DoorWork *door;
    u8 *pCount;
    void (*callback)(void *);

    work = gMotionWork;
    gCurrentActor = work;
    door = &g_doorWork;
    if (gDoorTransitionCnt != 0) {
        pCount = &door->cnt;
        do {
            if (door->flg & 0x40) {
                advanceAnimationFrame(work, work->kan, work->seq, 0x200);
            } else {
                if (door->cnt == 0xA) {
                    work->seqOffset = 0x70001;
                    advanceAnimationFrame(work, work->kan, work->seq, 0x200);
                }
                if (door->cnt < 0xA) {
                    advanceAnimationFrame(work, work->kan, work->seq, 0x200);
                } else {
                    advanceAnimationFrame(work, work->kan, work->seq, 0x100);
                }
            }
            fadeSet(0x200, 0, 6, 1);
            fadeAdjust(0, 0x400, 0xFFFFFF, 0);
            fadeSet(0x203, 0, 7, 3);
            fadeAdjust(3, 0x400, 0xFFFFFF, 0);
            updateCameraOrbitView();
            callback = work->callbackA;
            if (callback != NULL) {
                callback(work);
            }
            transformEntityParts(work, work->parts, work->flags, (u8 *)work + 0x38);
            callback = work->callbackB;
            if (callback != NULL) {
                callback(work);
            }
            taskSleep(1);
            (*pCount)--;
        } while (door->cnt != 0);
    }
    door->cnt = 0x3C;
}
