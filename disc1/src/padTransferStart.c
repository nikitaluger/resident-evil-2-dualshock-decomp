extern s32 (*gPadTransferCallback)();
extern s32 gPadTransferStatus;
s32 sioTransferByte(s32 work, s32 data);

/**
 * First step of the pad transfer state machine (handler table entry 0 at
 * 0x800C3A20, before send/check/actuator): runs the pad transfer callback on
 * the port work area, keeps its result in gPadTransferStatus, then resets the
 * SIO0 receive state by handing sioTransferByte a negative byte.
 */
void padTransferStart(s32 work) {
    gPadTransferStatus = gPadTransferCallback(work);
    sioTransferByte(work, -2);
}
