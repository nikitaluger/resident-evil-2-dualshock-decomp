/* identical to func_80031E80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdLoadFileNo[];
extern s32 gCdLoadTaskFunc[];
extern s32 *gCdLoadDestPtr[];
extern char gCdLoadLabel[];

s32 cdReadSectors(s32, s32, s32, char *);
void startTaskSlot(s32, s32);

/**
 * Loads one CD file from the load table (file number, destination pointer,
 * task function per 3-word record) into gCdLoadLabel's target, then starts
 * the matching task slot. Returns the number of bytes cdReadSectors copied.
 */
s32 loadCdTask(s32 taskSlot, s32 recordIdx) {
    s32 bytesRead;

    bytesRead = cdReadSectors(gCdLoadFileNo[recordIdx * 3], *gCdLoadDestPtr[recordIdx * 3], 0, gCdLoadLabel);
    startTaskSlot(taskSlot, gCdLoadTaskFunc[recordIdx * 3]);
    return bytesRead;
}
