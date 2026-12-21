/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdEventHandler;

/* Stores the CD event handler pointer into gCdEventHandler; called by initDsSystem to register the event handler used by the CD driver. */ void setCdEventHandler(s32 handler) {
    gCdEventHandler = handler;
}
