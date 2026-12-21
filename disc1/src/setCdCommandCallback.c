/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 cdCommandCallback;

/* Stores the CD command callback pointer into cdCommandCallback; called by initDsSystem to register the command callback used by the CD driver. */ void setCdCommandCallback(s32 callback) {
    cdCommandCallback = callback;
}
