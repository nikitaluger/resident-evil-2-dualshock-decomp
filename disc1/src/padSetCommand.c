/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 padWorkSetCommand();
extern s32 (*getPadPort)();

/* Gets the current pad port work via getPadPort, then sets its command and value through padWorkSetCommand. */ void padSetCommand(s32 pad, s32 command, s32 value) {
    padWorkSetCommand(getPadPort(), command, value);
}
