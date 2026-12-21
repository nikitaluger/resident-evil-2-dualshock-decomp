/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdIssueCallback;

/* Stores the CD issue callback pointer into gCdIssueCallback; called by initDsSystem to register the callback used by the CD driver. */ void setCdIssueCallback(s32 callback) {
    gCdIssueCallback = callback;
}
