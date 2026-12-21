extern void *gRoomWork;
extern s16 gViewIndex;

void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void updateDiedemoCamera(void);
void renderDieDemoFrame(void);

/* Room work as the death demo sees it: the per-view state array hangs off 0x2C. */
typedef struct {
    char pad0[0x2C];
    s32 viewStateOfs;
} DiedemoRoomWork;

/* Live death-demo camera counters (part of the camera state at gDiedemoCamera + 0x1B4). */
typedef struct {
    char pad0[0x1B6];
    u16 fadeStage;   /* 0x1B6: bumped once the frame counter reaches 0xA3 */
    u16 frame;       /* 0x1B8: frames since the death demo started */
} DiedemoCameraCounters;
extern DiedemoCameraCounters gDiedemoCamera;

/* Per-view death-demo state: three countdown timers and a wrapping value. */
typedef struct {
    char pad0[0x4];
    u8 timer0;       /* 0x04: countdown timers, saturating at zero */
    u8 timer1;       /* 0x05 */
    u8 timer2;       /* 0x06 */
    char pad7[0x1B];
    u16 wrapValue;   /* 0x22: reduced by 0x64 once it reaches 0x65 */
} DiedemoViewState;

/**
 * Advances one frame of the death-demo scene: draws the demo frame, updates the
 * camera, counts frames (triggering the fade at frame 0x6E and bumping the stage
 * after 0xA3) and ticks the per-view countdown timers and wrapping value.
 */
void updateDiedemoFrame(void) {
    DiedemoViewState *view;
    u16 count;
    u8 timer;
    u8 next;
    u16 value;

    view = (DiedemoViewState *)(((DiedemoRoomWork *)gRoomWork)->viewStateOfs + gViewIndex * 0x28);
    renderDieDemoFrame();
    updateDiedemoCamera();

    count = gDiedemoCamera.frame + 1;
    gDiedemoCamera.frame = count;
    if ((s16)count == 0x6E) {
        fadeSet(0x200, 0x200, 7, 3);
    }
    if ((s16)gDiedemoCamera.frame >= 0xA3) {
        gDiedemoCamera.fadeStage++;
    }

    timer = view->timer0;
    next = timer - 1;
    if (timer == 0) {
        next = 0;
    }
    timer = view->timer1;
    view->timer0 = next;
    if (timer != 0) {
        next = timer - 1;
    } else {
        next = 0;
    }
    timer = view->timer2;
    view->timer1 = next;
    if (timer != 0) {
        timer = timer - 1;
    } else {
        timer = 0;
    }
    value = view->wrapValue;
    view->timer2 = timer;
    if (value >= 0x65U) {
        count = value - 0x64;
    } else {
        count = value;
    }
    view->wrapValue = count;
}
