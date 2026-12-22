void InterruptCallback(s32, s32);
void ssVsyncCallback(s32);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
extern s32 gSeqManualTick;
extern s32 gSeqVsyncCb;
extern u8 gSeqVsyncTick;
extern u8 gSeqHalfRateTick;
extern u8 gSeqAlarmTick;

/**
 * Stops sequencer ticking when not in manual-tick mode. Disables the active VSYNC or RCNT alarm
 * callback, clears sequencer tick state, and marks the alarm tick as stopped (0x7F).
 */
void SsEnd(void) {
    if (gSeqManualTick == 0) {
        gSeqHalfRateTick = 0;
        if (gSeqAlarmTick != 0x7F) {
            EnterCriticalSection();
            if (gSeqVsyncTick != 0) {
                ssVsyncCallback(0);
                gSeqVsyncTick = 0;
            } else if (gSeqAlarmTick == 0) {
                InterruptCallback(0, gSeqVsyncCb);
                gSeqVsyncCb = 0;
            } else {
                InterruptCallback(6, 0);
            }
            ExitCriticalSection();
            gSeqAlarmTick = 0x7F;
        }
    }
}
