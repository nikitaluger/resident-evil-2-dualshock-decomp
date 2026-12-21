/* identical to func_8008A110 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void clearCdCmdEntry(void *arg0);
void func_8008B094(s32 arg0);
void func_8008B0A4(s32 arg0);
void func_8008B0B4(s32 arg0);
s32 func_8008BCE8(void);
void initCdSubsystem(void);
extern s32 gCdResultData;
extern s8 D_800C3D44;
extern char D_800C3D45[];
extern s32 D_800C3D50;
extern s8 D_800C3D54;
extern char D_800C3D55[];
extern s32 D_800C3D60;
extern s8 D_800C3D64;
extern char D_800C3D65[];
extern char dsCmdQueue[];
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;
extern char dsCmdIds[];
extern s32 dsCmdQueueIdx;
extern s32 dsCmdCallback;
extern s32 D_800DCC64;
extern void dsCmdExec(void);
extern void cdDispatchPendingCommand(void);
extern void cdEnqueueCommand(void);

/* Clears the CD command/result buffers and arms the three CD command callbacks */ s32 initCdCommandQueue(void) {
    char *cmdEntry;
    s32 entry_idx;
    s32 clear_off;
    s32 clear_idx;

    if (func_8008BCE8() != 0) {
        return 0;
    }
    clear_idx = 0;
    dsCmdCallback = 0;
    D_800DCC64 = 0;
    D_800C3D60 = 0;
    D_800C3D50 = 0;
    gCdResultData = 0;
    D_800C3D64 = 0;
    D_800C3D54 = 0;
    D_800C3D44 = 0;
    do {
        D_800C3D45[clear_idx] = 0;
        D_800C3D55[clear_idx] = 0;
        D_800C3D65[clear_idx] = 0;
        clear_idx += 1;
    } while (clear_idx < 8);
    entry_idx = 0;
    cmdEntry = dsCmdQueue;
    do {
        clearCdCmdEntry(cmdEntry);
        entry_idx += 1;
        cmdEntry += 0x18;
    } while (entry_idx < 8);
    clear_off = 0x70;
    dsCmdIndex = 0;
    dsCmdHead = 0;
    dsCmdCount = 0;
    do {
        *(s32 *)(dsCmdIds + clear_off) = 0;
        clear_off -= 0x10;
    } while (clear_off >= 0);
    dsCmdQueueIdx = 0;
    initCdSubsystem();
    func_8008B0A4((s32)dsCmdExec);
    func_8008B0B4((s32)cdEnqueueCommand);
    func_8008B094((s32)cdDispatchPendingCommand);
    return 1;
}
