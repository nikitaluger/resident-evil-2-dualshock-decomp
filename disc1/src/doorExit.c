extern void *pDoor;
extern s32 gSystemFlg[];
extern s32 Player_Pos_x;
extern s8 gMainVloop;
u32 isFadeDone(s32 arg0);
void TaskSleep(s32 arg0);
void setFadeMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setFadeEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void stageSoundEffect(s32 arg0, s32 *arg1);
void releaseCdAsyncSlot(void);

/**
 * Door transition task: waits until the fade finishes, re-arms the fade for the door exit (attribute
 * 0x200, priority 1, level 0x7FFF, white), and plays the door sound at the player position when the
 * door work flag at +0x248 is set. Finally it resets the main loop counter, clears the SYS_DOOR bit
 * (0x02000000) of the system flags and releases the CD async slot.
 */
void doorExit(void) {
    u32 fadeStatus;

Door_exit_wait:
    fadeStatus = isFadeDone(0);
    if (fadeStatus == 0) {
        TaskSleep(1);
        goto Door_exit_wait;
    }
    setFadeMode(0x200, 0, 7, 1);
    setFadeEntry(0, 0x7FFF, 0xFFFFFF, 0);
    if (*(u16 *)((u8 *)pDoor + 0x248) != 0) {
        stageSoundEffect(0x10000, &Player_Pos_x);
    }
    gMainVloop = 2;
    gSystemFlg[0] &= 0xFDFFFFFF;
    releaseCdAsyncSlot();
}
