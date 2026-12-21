extern s32 gCdCmdResult[];
extern s8 gCdCmdResultCode;
extern s32 gCdDataResult[];
extern s8 gCdDataResultCode;
extern void (*gDsEventHook)(s32 event, u8 *data);
void dsCQFlush(s32 arg0);
void dsRestoreEventHook(void);
void cdResultCopy(u8 *dst, u8 *src);

/**
 * CD event dispatcher: when a CD command or data transfer finishes it marks the
 * matching result block (command vs data) ready, saves the raw event code and
 * copies the payload after it. Event 5 with bit 0x10 set first flushes the
 * command queue, and every event is finally passed to the registered DS hook.
 */
void handleCdEvent(s32 cdEvent, u8 *eventData) {
    s32 code;
    s32 *result;
    u8 *resultData;

    code = cdEvent;
    if ((code & 0xFF) == 5) {
        if (*eventData & 0x10) {
            dsCQFlush(5);
            dsRestoreEventHook();
        }
    }
    if ((code & 0xFF) != 4) {
        if ((code & 0xFF) < 5) {
            if ((code & 0xFF) == 1) {
                goto block_9;
            }
        } else if ((code & 0xFF) == 5) {
block_9:
            result = &gCdCmdResult;
            resultData = (u8 *)result + 5;
            *result = 1;
            gCdCmdResultCode = code;
            cdResultCopy(resultData, eventData);
        }
    } else {
        result = &gCdDataResult;
        resultData = (u8 *)result + 5;
        *result = 1;
        gCdDataResultCode = code;
        cdResultCopy(resultData, eventData);
    }
    if (gDsEventHook != NULL) {
        gDsEventHook(code & 0xFF, eventData);
    }
}
