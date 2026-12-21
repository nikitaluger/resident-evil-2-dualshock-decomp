/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 cdCmdCount;

/* Returns the CD command count (cdCmdCount), part of the CD status block. */ s32 getCdCmdCount(void) {
    return cdCmdCount;
}
