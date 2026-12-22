/* identical to func_8008AAC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gCdPrimaryCmdStatus[];
extern u8 gCdPrimaryCmdCode;
extern u8 gCdSecondaryCmdStatus[];
extern u8 gCdSecondaryCmdCode;
extern void cdWaitReady(s32);
extern void copy8(s32, u8 *);

/**
 * Polls the CD drive and, when one of the two CD result slots is marked ready, clears that slot,
 * copies its 8-byte payload to the destination buffer, and returns the slot's result byte.
 */
u8 cdCopyReadyResult(s32 dst) {
    s32 slot;
    u8 resultByte;

    cdWaitReady(0);
    if (*(s32 *)gCdSecondaryCmdStatus == 1)
    {
      slot = 4;
    }
    else
    {
        slot = *(s32 *)gCdPrimaryCmdStatus == 1;
    }
    if (slot == 4)
    {
        *(s32 *)gCdSecondaryCmdStatus = 0;
        copy8(dst, gCdSecondaryCmdStatus + 5);
        return gCdSecondaryCmdCode;
    }
    if (slot == 1)
    {
        *(s32 *)gCdPrimaryCmdStatus = 0;
        copy8(dst, gCdPrimaryCmdStatus + 5);
        return gCdPrimaryCmdCode;
    }
    return 0;
}
