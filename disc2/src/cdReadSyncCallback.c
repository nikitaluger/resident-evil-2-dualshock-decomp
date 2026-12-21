extern s32 cdReadSector[];
extern s32 cdReadLastSector;
extern void (*cdReadCallback)(s32, u8 *, void *);
extern s32 cdReadRestart;
extern s32 cdReadRetries;

s32 func_8008AC0C(void);
u8 cdGetStatus(void);
void *cdGetPos(void);
s32 cdReadData(void *arg0, s32 arg1);
s32 dsPosToSector(void *arg0);
void cdRestartRead(void);
s32 func_8008CC58(s32 arg0);

/**
 * CD sync callback for streamed disc reads. Services the data-ready, data-end
 * and disk-error interrupts: it tracks the sector being read, notifies the game
 * through cdReadCallback, and re-arms the read when a restart is pending and
 * retries remain.
 */
void cdReadSyncCallback(u8 intr, u8 *result) {
    s32 pos[4];
    s32 savedParam;
    s32 posSector;
    s32 intrCode;
    s32 *sectorPtr;
    s32 one;

    sectorPtr = cdReadSector;
    if (*sectorPtr == -1) {
        *sectorPtr = dsPosToSector(cdGetPos());
    }
    intrCode = intr & 0xFF;
    one = 1;

    if (intrCode == one) {
        if (cdGetStatus() & 0x20) {
            savedParam = func_8008CC58(0);
            cdReadData(pos, 3);
            func_8008CC58(savedParam);
            posSector = dsPosToSector(pos);
            if (posSector == *sectorPtr) {
                if ((cdReadCallback != NULL) && (cdReadLastSector < posSector)) {
                    cdReadCallback(1, result, pos);
                    cdReadLastSector = posSector;
                }
                cdReadSector[0]++;
            } else {
                goto set_flag;
            }
        } else {
            if ((cdReadCallback != NULL) && (*sectorPtr > cdReadLastSector)) {
                cdReadCallback(1, result, pos);
                cdReadLastSector = *sectorPtr;
            }
            cdReadSector[0]++;
        }
    } else if ((intr & 0xFF) == 4) {
        if (cdReadCallback != NULL) {
            cdReadCallback(4, result, pos);
        }
    } else if (*result & 0x10) {
        if (cdReadCallback != NULL) {
            cdReadCallback(5, result, pos);
        }
        return;
    } else {
        if ((func_8008AC0C() == 0) && !(*result & 0xA0)) {
set_flag:
            cdReadRestart = one;
        } else {
            goto check_end;
        }
    }

check_end:
    if (cdReadRestart == 1) {
        if ((cdReadRetries > 0) || (cdReadRetries == -1)) {
            cdRestartRead();
            if (cdReadRetries > 0) {
                cdReadRetries--;
            }
        } else if (cdReadCallback != NULL) {
            cdReadCallback(5, result, pos);
        }
        cdReadRestart = 0;
    }
}
