/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 padSetMainMode();
extern s32 (*getPadPort)();

/**
 * Sets the main mode and offset of the pad port returned by the getPadPort hook, masking both to a
 * byte before calling padSetMainMode. The first parameter is unused; the function returns whatever
 * padSetMainMode returns.
 */
void padSetCurrentMainMode(s32 unused, s32 mode, s32 offset) {
    padSetMainMode(getPadPort(), mode & 0xFF, offset & 0xFF);
}
