/* identical to func_8008C374 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
s32 cdReadData(s32 arg0, s32 arg1);
s32 cdReadDataAsync(s32 arg0, s32 arg1);
void cdReadStop(void);
extern s32 cdReadSectorWords;
extern s32 cdReadBuffer;
extern s32 cdReadSectorsLeft;
extern s32 gCdReadAsync;
extern s32 cdReadResultPtr;
extern s32 cdReadStartTick;
extern s32 cdReadNowTick;
extern s32 (*cdReadDoneCallback)(s32 arg0, s32 arg1);

/**
 * Handles one CD read event for the streaming read engine: transfers the sector
 * just read into the read buffer (asynchronously when gCdReadAsync is set),
 * advances the buffer and the sectors-left count, and treats a read that has
 * made no progress within CD_READ_TIMEOUT ticks as failed.  When the read
 * completes or fails it stops the drive and reports status 2 (done) or
 * 5 (error) to the registered completion callback.
 */
void cdReadSectorHandler(s32 intr, s32 result) {
    s32 status;
    s32 now;

    status = intr;
    cdReadNowTick = vblankTimer(-1);
    if (gCdReadAsync & 1) {
        if (cdReadSectorsLeft > 0) {
            cdReadDataAsync(cdReadBuffer, cdReadSectorWords);
            cdReadResultPtr = result;
            return;
        }
        cdReadStop();
        if (cdReadDoneCallback != NULL) {
            if (cdReadSectorsLeft < 0) {
                status = 5;
            }
            cdReadDoneCallback(status & 0xFF, result);
        }
    } else {
        if (cdReadSectorsLeft > 0) {
            cdReadData(cdReadBuffer, cdReadSectorWords);
            cdReadBuffer += cdReadSectorWords * 4;
            cdReadSectorsLeft -= 1;
        }
        now = vblankTimer(-1);
        if ((cdReadStartTick + CD_READ_TIMEOUT) < now) {
            cdReadSectorsLeft = -1;
        }
        if ((cdReadSectorsLeft == 0) || ((now = vblankTimer(-1)), (cdReadStartTick + CD_READ_TIMEOUT) < now)) {
            cdReadStop();
            if (cdReadDoneCallback != NULL) {
                status = 2;
                if (cdReadSectorsLeft < 0) {
                    status = 5;
                }
                cdReadDoneCallback(status & 0xFF, result);
            }
        }
    }
}
