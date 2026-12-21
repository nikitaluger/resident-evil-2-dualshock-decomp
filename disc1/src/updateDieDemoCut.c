extern void *gCurrentRoom;
extern s16 gCutNo;

void setFadeMode(s32 slot, s32 add, s32 mask, s32 pri);
void updateDieDemoCamera(void);
void renderDieDemoFrame(void);

/* Partial view of the room work area (D_800CE324): +0x2C is the per-cut table. */
typedef struct {
    char pad0[0x2C];
    s32 cutEntries;
} RoomCutView;

/* Die-demo global state (D_801936BC): rno is the sequence number, ctr the frame counter. */
typedef struct {
    char pad0[0x1B6];
    u16 rno;
    u16 ctr;
} DieDemoState;
extern DieDemoState dieDemo;

/* One per-cut entry, 0x28 bytes apart in the table at gCurrentRoom->cutEntries. Only the
   members this update touches are named: three saturating countdowns and a
   counter that wraps at 100. */
typedef struct {
    char pad0[0x4];
    u8 m4;
    u8 m5;
    u8 m6;
    char pad7[0x1B];
    u16 m22;
} DieCutEntry;

/**
 * Per-frame update of the current death-demo cut: refreshes the view and camera,
 * advances the die-demo frame counter (starting a fade at frame 0x6E and moving to
 * the next sequence entry from frame 0xA3 on), then decays the cut entry's three
 * saturating counters and its counter that wraps at 100.
 */
void updateDieDemoCut(void) {
    DieCutEntry *cut;
    u16 value;
    u8 cur;
    u8 next;
    u16 old22;

    cut = (DieCutEntry *)(((RoomCutView *)gCurrentRoom)->cutEntries + gCutNo * 0x28);
    renderDieDemoFrame();
    updateDieDemoCamera();

    value = dieDemo.ctr + 1;
    dieDemo.ctr = value;
    if ((s16)value == 0x6E) {
        setFadeMode(0x200, 0x200, 7, 3);
    }
    if ((s16)dieDemo.ctr >= 0xA3) {
        dieDemo.rno++;
    }

    cur = cut->m4;
    next = cur - 1;
    if (cur == 0) {
        next = 0;
    }
    cur = cut->m5;
    cut->m4 = next;
    if (cur != 0) {
        next = cur - 1;
    } else {
        next = 0;
    }
    cur = cut->m6;
    cut->m5 = next;
    if (cur != 0) {
        cur = cur - 1;
    } else {
        cur = 0;
    }
    old22 = cut->m22;
    cut->m6 = cur;
    if (old22 >= 0x65U) {
        value = old22 - 0x64;
    } else {
        value = old22;
    }
    cut->m22 = value;
}
