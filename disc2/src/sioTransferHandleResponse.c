/* identical to func_800977AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 gSioTransferSetupActive;
extern void (*gSioTransferSetupFn)(s32);
extern s32 gPadDirectActiveFlag;
extern s32 gSioTransferSize;

s32 padExecCommand(void *, s32);

/** SIO transfer state: optionally runs setup callbacks, sends a command (0 or direct-active flag), then validates the response nibble and stores the derived transfer size in gSioTransferSize. */
s32 sioTransferHandleResponse(u8 *ctx) {
    s32 response;
    s32 cmd;

    if (gSioTransferSetupActive != 0) {
        gSioTransferSetupFn(*(s32 *)(ctx + 0xC) + 0x1E0);
        gSioTransferSetupFn(*(s32 *)(ctx + 0xC) + 0x2D0);
    }
    cmd = 0;
    if (ctx[0x36] == 0) {
        cmd = gPadDirectActiveFlag;
    }
    response = padExecCommand(ctx, cmd);
    if (response < 0) {
        return response;
    }
    if ((response & 0xF0) == 0) {
        return -9;
    }
    if ((gSioTransferSize = (response & 0xF) * 2) == 0) {
        gSioTransferSize = 0x20;
    }
    return 0;
}
