extern s32 gGameStatusFlags[];
extern s8 gCdXaState;
void setDsCommandHook(s32 arg0);
s32 dsCQEnqueue(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void spuSetInputMix(s32 arg0, s32 arg1, s32 arg2);
void fadeCdVolumeToLevel(s32 arg0);

/* Stops CD XA playback: clears the DS command hook, enqueues CD command type 9 until accepted, resets gCdXaState, clears status flag bit 0x20, disables the SPU CD input mix and fades CD volume to 0. */ void stopCdXa(void) {
    setDsCommandHook(0);
    while (dsCQEnqueue(9, 0, 0, -1) == 0) {
    }
    gCdXaState = 0;
    (*(s32 *)((0 << 2) + (u8 *)gGameStatusFlags)) &= ~0x20;
    spuSetInputMix(0, 0, 0);
    fadeCdVolumeToLevel(0);
}
