/* identical to func_8008AD6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdPrimaryCmdStatus[];
extern s8 gCdPrimaryCmdCode;
extern s32 gCdSecondaryCmdStatus[];
extern s8 gCdSecondaryCmdCode;
extern void (*gCdSyncCallback)(s32 arg0, u8 *arg1);
void execCommandQueue(s32 arg0);
void cdReadReset(void);
void copy8(u8 *arg0, u8 *arg1);

/* CD command dispatcher: for commands 1/5 stores command code + 8 data bytes in the primary CD command slot (with command 5 + 0x10 flag also executing the queue), for command 4 in the secondary slot, then invokes the CD command callback. Part of the CD driver. */ void cdEnqueueCommand(s32 cmd, u8 *arg1) {
    s32 arg0;
    s32 *p;
    u8 *var_a0;
    arg0 = cmd;

    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            execCommandQueue(5);
            cdReadReset();
        }
    }
    if ((arg0 & 0xFF) != 4) {
        if ((arg0 & 0xFF) < 5) {
            if ((arg0 & 0xFF) == 1) {
                goto block_9;
            }
        } else if ((arg0 & 0xFF) == 5) {
block_9:
            p = &gCdPrimaryCmdStatus;
            var_a0 = (u8 *)p + 5;
            *p = 1;
            gCdPrimaryCmdCode = arg0;
            copy8(var_a0, arg1);
        }
    } else {
        p = &gCdSecondaryCmdStatus;
        var_a0 = (u8 *)p + 5;
        *p = 1;
        gCdSecondaryCmdCode = arg0;
        copy8(var_a0, arg1);
    }
    if (gCdSyncCallback != NULL) {
        gCdSyncCallback(arg0 & 0xFF, arg1);
    }
}
