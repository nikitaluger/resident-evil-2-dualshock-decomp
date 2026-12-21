extern s32 gDsSectorPos[];
extern s32 gDsLastSectorPos;
extern void (*gDsEventCallback)(s32, u8 *, void *);
extern s32 gDsReadEndFlag;
extern s32 gDsRetryCount;

s32 getDsQueueCount(void);
u8 getCdPrevStatusDetail(void);
void *getCdPosition(void);
s32 cdDmaRead(void *arg0, s32 arg1);
s32 cdPosToFrameCount(void *arg0);
void queueCdCommandAtCurrentPos(void);
s32 dsSetIntrCallback(s32 arg0);

/**
 * CD read callback that tracks sector position, reports data-ready/data-end/error events through the
 * registered callback, and schedules retries on read errors.
 */
void CdReadyCallback(u8 arg0, u8 *arg1) {
    s32 sp10[4];
    s32 temp;
    s32 v;
    s32 masked;
    s32 *p32c;
    s32 one;

    p32c = gDsSectorPos;
    if (*p32c == -1) {
        *p32c = cdPosToFrameCount(getCdPosition());
    }
    masked = arg0 & 0xFF;
    one = 1;

    if (masked == one) {
        if (getCdPrevStatusDetail() & 0x20) {
            temp = dsSetIntrCallback(0);
            cdDmaRead(sp10, 3);
            dsSetIntrCallback(temp);
            v = cdPosToFrameCount(sp10);
            if (v == *p32c) {
                if ((gDsEventCallback != NULL) && (gDsLastSectorPos < v)) {
                    gDsEventCallback(1, arg1, sp10);
                    gDsLastSectorPos = v;
                }
                gDsSectorPos[0]++;
            } else {
                goto set_flag;
            }
        } else {
            if ((gDsEventCallback != NULL) && (*p32c > gDsLastSectorPos)) {
                gDsEventCallback(1, arg1, sp10);
                gDsLastSectorPos = *p32c;
            }
            gDsSectorPos[0]++;
        }
    } else if ((arg0 & 0xFF) == 4) {
        if (gDsEventCallback != NULL) {
            gDsEventCallback(4, arg1, sp10);
        }
    } else if (*arg1 & 0x10) {
        if (gDsEventCallback != NULL) {
            gDsEventCallback(5, arg1, sp10);
        }
        return;
    } else {
        if ((getDsQueueCount() == 0) && !(*arg1 & 0xA0)) {
set_flag:
            gDsReadEndFlag = one;
        } else {
            goto check_end;
        }
    }

check_end:
    if (gDsReadEndFlag == 1) {
        if ((gDsRetryCount > 0) || (gDsRetryCount == -1)) {
            queueCdCommandAtCurrentPos();
            if (gDsRetryCount > 0) {
                gDsRetryCount--;
            }
        } else if (gDsEventCallback != NULL) {
            gDsEventCallback(5, arg1, sp10);
        }
        gDsReadEndFlag = 0;
    }
}
