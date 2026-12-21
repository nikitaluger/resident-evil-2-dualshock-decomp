/* identical to func_80051B04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gAotCallback;
extern u8 gAotCallbackState;
s32 startMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 findItemSlotById(s32 arg0);
extern u8 gGpuWork[];
extern s32 gSysFlag;
extern s32 gSystemFlags;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;
extern u8 gItemUseFlags;

/**
 * State callback installed by the AOT item-use trigger. The first call checks whether item 0x1E is in
 * the inventory and starts the use message, or restores the saved system flags and drops the callback;
 * the second call waits on the item-use input flags, either starting the door demo (setting gSysFlag
 * bit 0x40000) or restoring the saved flags, then clears the callback state.
 */
void aotItemUseCallback(void) {
    u8 *gameWork;
    s32 callbackState;

    gameWork = gGpuWork;
    callbackState = gAotCallbackState;
    switch (callbackState) {
    case 0:
        if (findItemSlotById(0x1E) >= 0) {
            startMessage(0, 0x100, 1, 0xFF000000);
            gAotCallbackState = 1;
            return;
        }
        gSystemFlags = gSavedSystemFlags;
        startMessage(0, 0x100, 0, 0xFF000000);
        gAotCallback = 0;
        gAotCallbackState = 0;
        return;
    case 1:
        if ((gItemUseFlags & 0x80) == 0) {
            if ((gItemUseFlags & 1) == 0) {
                gDoorDemoFlag = 1;
                gSysFlag |= 0x40000;
            } else {
                gSystemFlags = gSavedSystemFlags;
            }
            *(s32 *)(gameWork + 0x82B4) = 0;
            *(u8 *)(gameWork + 0x8062) = 0;
        }
        break;
    }
}
