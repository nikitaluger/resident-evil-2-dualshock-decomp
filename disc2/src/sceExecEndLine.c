/* identical to func_800582B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int detachLinePacket(void);

/**
 * SCE script command that detaches the active line packet and advances the script data pointer by one
 * byte.
 */
int sceExecEndLine(SCE_TASK *task) {
    ((int (*)(void)) detachLinePacket)();
    task->Data++;
    return 1;
}
