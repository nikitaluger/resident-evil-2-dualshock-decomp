/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void initRingStatus(s32, u32); /* matched callee */
extern s32 Stframe_no;
extern s16 Stsector_offset;
extern s32 stCdIntrFlag;
extern s32 StFinalSector;
extern s32 StRingIdx1;
extern s32 StRingIdx2;
extern s32 StRingIdx3;
extern u32 StRingSize;

/**
 * Resets the CD streaming ring buffer: clears the ring read/write indices, final-sector marker, sector
 * offset, frame number and CD interrupt flag, then clears the status word of every ring entry. Called
 * by StSetRing when a new ring buffer is installed.
 */
void stClearRing(void) {
    StRingIdx3 = 0;
    StRingIdx2 = 0;
    StRingIdx1 = 0;
    StFinalSector = 0;
    initRingStatus(0, StRingSize);
    stCdIntrFlag = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
}
