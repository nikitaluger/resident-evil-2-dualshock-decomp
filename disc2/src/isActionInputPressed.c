/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gKeyTrigger;

/* Returns nonzero when any of the action/confirm input buttons in the 0x34F trigger mask were pressed this frame. */ s32 isActionInputPressed(void) {
    return (gKeyTrigger & 0x34F) != 0;
}
