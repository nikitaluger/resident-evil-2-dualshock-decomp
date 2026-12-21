s32 getVideoMode(void);
/**
 * Initializes a DRAWENV (GPU drawing environment) for a screen rectangle: sets the clip rectangle and
 * drawing offsets to (x, y, w, h), clears the texture window, sets tpage 10 and dfe 1, and derives the
 * background flag from the rectangle height and the current video mode (PAL allows a taller screen).
 * Returns the environment pointer.
 */
void *setDefDrawEnv(void *env, s16 x, s16 y, s16 w, s32 h) {
    s32 videoMode;
    videoMode = getVideoMode();
    *(s16 *)((s8 *)env + 0) = x;
    *(s16 *)((s8 *)env + 2) = y;
    *(s16 *)((s8 *)env + 4) = w;
    *(s16 *)((s8 *)env + 0xC) = 0;
    *(s16 *)((s8 *)env + 0xE) = 0;
    *(s16 *)((s8 *)env + 0x10) = 0;
    *(s16 *)((s8 *)env + 0x12) = 0;
    *(s8 *)((s8 *)env + 0x19) = 0;
    *(s8 *)((s8 *)env + 0x1A) = 0;
    *(s8 *)((s8 *)env + 0x1B) = 0;
    *(s8 *)((s8 *)env + 0x16) = 1;
    *(s16 *)((s8 *)env + 6) = (s16) h;
    if (videoMode != 0) {
        *(s8 *)((s8 *)env + 0x17) = h < 0x121;
    } else {
        *(s8 *)((s8 *)env + 0x17) = h < 0x101;
    }
    *(s16 *)((s8 *)env + 8) = x;
    *(s16 *)((s8 *)env + 0xA) = y;
    *(s16 *)((s8 *)env + 0x14) = 0xA;
    *(s8 *)((s8 *)env + 0x18) = 0;
    return env;
}
