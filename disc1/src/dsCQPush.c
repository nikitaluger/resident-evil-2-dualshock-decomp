extern u8 gDsResultRing[];
extern u8 gDsResultRingStatus[];
extern s32 gDsResultRingHead[];
void cdResultCopy(u8 *arg0, s32 arg1);

/**
 * Push one CD result into the 8-entry result ring: store the command code, status byte and 8-byte
 * payload, then advance the head index and wrap it to 0 after entry 7.
 */
void dsCQPush(s32 code, s32 status, s32 result) {
    s32 *pHead;
    u8 *pResult;

    pHead = gDsResultRingHead;
    *(s32 *)(gDsResultRing + *pHead * 0x10) = code;
    *(s8 *)(gDsResultRingStatus + *pHead * 0x10) = status;
    pResult = (u8 *)pHead - 0x7B;
    cdResultCopy(pResult + *pHead * 0x10, result);
    *pHead += 1;
    if (*pHead >= 8) {
        *pHead = 0;
    }
}
