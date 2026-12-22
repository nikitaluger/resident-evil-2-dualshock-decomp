/** Initialise a Psy-Q display environment for the current render buffer: sets the
 * display rectangle (x, y, w, h), clears the screen offset window and the
 * interlace/24-bit colour flags, and returns the environment pointer. */
DispEnv *initDispEnv(DispEnv *env, s16 x, s16 y, s16 w, s32 h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 0;
    env->screen.h = 0;
    env->pad11 = 0;
    env->isinter = 0;
    env->pad13 = 0;
    env->isrgb24 = 0;
    env->disp.h = h;
    return env;
}
