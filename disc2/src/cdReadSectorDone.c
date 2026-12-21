s32 vblankTimer(s32 arg0);
extern s32 cdReadSectorWords;
extern s32 cdReadBuffer[];
extern s32 cdReadSectorsLeft;
extern s32 cdReadResultPtr;
extern s32 cdReadStartTick;
extern void (*cdReadDoneCallback)(s32, s32);

void cdReadStop(void);

/**
 * Advances the CD read buffer after an async sector completes, counts sectors down, treats a stalled
 * read as timeout, and reports completion or error to the registered callback.
 */
void cdReadSectorDone(void) {
    s32 status;

    cdReadBuffer[0] += cdReadSectorWords * 4;
    cdReadSectorsLeft -= 1;
    if (vblankTimer(-1) > (cdReadStartTick + CD_READ_TIMEOUT)) {
        cdReadSectorsLeft = -1;
    }
    if ((cdReadSectorsLeft == 0) || (vblankTimer(-1) > (cdReadStartTick + CD_READ_TIMEOUT))) {
        cdReadStop();
        if (cdReadDoneCallback != NULL) {
            status = 2;
            if (cdReadSectorsLeft < 0) {
                status = 5;
            }
            cdReadDoneCallback(status, cdReadResultPtr);
        }
    }
}
