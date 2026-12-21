/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void clearWords(s32 *, s32); /* matched callee */
extern s32 gPadData0;
extern s32 gPadData1;
extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern u8 gKeyConfigIdx;
extern s16 gRoomNoOld;
extern s16 gCutNoOld;
extern s16 gFadeWork;
extern s16 gFadeWork1Level;
extern s16 gFadeWork2Level;
extern s16 gFadeWork3Level;
extern u8 gKeyConfigPending;
extern s8 gMessageFlags;

/**
 * Resets the in-game work block after a game or room transition: clears the status flags and the whole
 * save-data image, marks all four fade slots inactive, resets both pad receive buffers, invalidates
 * the saved room/cut numbers, clears the message flags, drops most system flags and commits the
 * pending key configuration.
 */
void resetGameWork(void) {
    clearWords(&gGameStatusFlags, 0x1419);
    gFadeWork = -1;
    gFadeWork1Level = -1;
    gFadeWork2Level = -1;
    gFadeWork3Level = -1;
    gCutNoOld = -1;
    gRoomNoOld = -1;
    gPadData0 = 0xFFFF0000;
    gPadData1 = 0xFFFF0000;
    gMessageFlags = 0;
    gSystemFlg &= 0x010008D9;
    gKeyConfigIdx = gKeyConfigPending;
}
