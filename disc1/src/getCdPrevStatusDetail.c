/* identical to getCdStatus (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 cdPrevStatusDetail;

/* Returns the previous CD status detail byte cdPrevStatusDetail. Used by the CD ready callback and command queueing code. */ u8 getCdPrevStatusDetail(void) {
    return cdPrevStatusDetail;
}
