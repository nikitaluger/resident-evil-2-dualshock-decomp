/**
 * Advances FMV playback by one frame: acquires a movie frame slot, updates the
 * movie control frame range, toggles the draw buffer, sets up the sprite
 * primitive, releases the slot, and returns a playback command (2 on timeout).
 */
s32 vblankTimer(s32 arg0);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 frame;      /* 0x08 */
    s32 unkC;
    u16 mode;       /* 0x10 */
} MovieFrameSlot;

typedef struct {
    u16 currentFrame;  /* 0x00 */
    u16 prevFrame;     /* 0x02 */
} MovieCtrl;

extern s32 acquireMovieFrameSlot(s32 *arg0, MovieFrameSlot **arg1);
extern void updateSpritePrimitive(void);
extern void setupSpritePacket(s32 arg0, s32 arg1);
extern s32 releaseMovieFrameSlot(s32 arg0);

extern u8 gMovieWork[];
extern MovieCtrl *gMovieCtrl;
extern s16 gDrawParams[];

s32 advanceMovieFrame(void) {
    s32 frameData;
    MovieFrameSlot *slot;
    s32 frame;
    s32 result;
    u32 timeoutCount;
    u8 *work;
    s16 *drawParams;
    s32 one;

    timeoutCount = 0;
    work = gMovieWork;
    drawParams = gDrawParams;
    one = 1;
    while (acquireMovieFrameSlot(&frameData, &slot) != 0) {
        vblankTimer(0);
        timeoutCount++;
        if (timeoutCount >= 0xB4U) {
            *(s8 *)(work + 0x15) = one;
            return 2;
        }
    }
    frame = slot->frame;
    gMovieCtrl->currentFrame = (u16)frame;
    if ((u32)(frame & 0xFFFF) >= *(u16 *)(work + 0xC) || (u32)(frame & 0xFFFF) < gMovieCtrl->prevFrame) {
        result = 1;
    } else {
        result = 0;
    }
    gMovieCtrl->prevFrame = gMovieCtrl->currentFrame;
    updateSpritePrimitive();
    *(u8 *)(work + 0x11) ^= 1;
    drawParams[0x26] = -(slot->mode != 0x140) & 0x30;
    drawParams[0x2C] = (u32)(slot->mode + 8) >> 4;
    setupSpritePacket(frameData, *(s32 *)(work + (*(u8 *)(work + 0x11) * 4)));
    releaseMovieFrameSlot(frameData);
    return result;
}
