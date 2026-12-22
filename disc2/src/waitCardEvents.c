/* identical to func_801C3C1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* batch */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

s32 TestEvent(s32);
extern s32 D_800D8CD4;
extern s32 D_800D8CDC;
extern s32 D_800D8CE0;
extern s32 gCardEventIoE;
extern s32 gCardEventError;
extern s32 gCardEventNew;
extern s32 gCardEventTimeout;

s32 func_801C3CB4(void) {
    s32 count = 0x3D08F;
    do {
        if (TestEvent(D_800D8CD4) != 0) return 0;
        if (TestEvent(D_800D8CDC) != 0) return 1;
        count--;
        if (TestEvent(D_800D8CE0) != 0) return 2;
    } while (count != 0);
    return 3;
}

/**
 * Polls four memory card TestEvent handles with a timeout, returning the index of the event that fired
 * or 3 on timeout.
 */
s32 waitCardEvents(void) {
    s32 count = 0x3D08F;
    do {
        if (TestEvent(gCardEventIoE) != 0) return 0;
        if (TestEvent(gCardEventError) != 0) return 1;
        if (TestEvent(gCardEventNew) != 0) return 2;
        if (TestEvent(gCardEventTimeout) != 0) return 3;
        count--;
    } while (count != 0);
    return 3;
}
