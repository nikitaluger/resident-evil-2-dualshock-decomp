/* identical to doorExitWaitTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gDoor;
extern s32 gSysFlag[];
extern s32 doorSoundPos;
extern s8 gStatusScreenBgFlag;
u32 fadeGetStatus(s32 arg0);
void taskSleep(s32 arg0);
void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void soundEffect(s32 arg0, s32 *arg1);
void taskExit(void);

/* Door exit wait task: waits for any fade to finish (sleeping 1 VI each loop), then starts a door-exit fade, adjusts the fade, plays a door sound if the door object has a sound flag, sets the status-screen background flag, clears a system flag bit, and exits the task. */ void doorExitWaitTask(void) {
    u32 fadeStat;

Door_exit_wait:
    fadeStat = fadeGetStatus(0);
    if (fadeStat == 0) {
        taskSleep(1);
        goto Door_exit_wait;
    }
    fadeSet(0x200, 0, 7, 1);
    fadeAdjust(0, 0x7FFF, 0xFFFFFF, 0);
    if (*(u16 *)((u8 *)gDoor + 0x248) != 0) {
        soundEffect(0x10000, &doorSoundPos);
    }
    gStatusScreenBgFlag = 2;
    gSysFlag[0] &= 0xFDFFFFFF;
    taskExit();
}
