/* identical to func_80034A04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *volatile gDoorWorkPtr;

/**
 * Initializes the active door-transition work: sets orbit centre, distance,
 * view angle and the transition count/flags for the door cutscene.
 */
void initDoorTransitionWork(void) {
    *(s16 *)((u8 *)gDoorWorkPtr + 0x0) = 0x17F4;
    *(s16 *)((u8 *)gDoorWorkPtr + 0x2) = 0;
    *(s16 *)((u8 *)gDoorWorkPtr + 0x4) = 0x6DB5;
    *(s16 *)((u8 *)gDoorWorkPtr + 0x6) = 0x400;
    *(s8 *)((u8 *)gDoorWorkPtr + 0xB) = 0;
    *(s8 *)((u8 *)gDoorWorkPtr + 0xA) = 0;
    *(s8 *)((u8 *)gDoorWorkPtr + 0x8) = 6;
    *(s8 *)((u8 *)gDoorWorkPtr + 0x9) = 0;
}
