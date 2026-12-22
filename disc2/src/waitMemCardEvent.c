/* identical to func_801C3CB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* batch */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

s32 TestEvent(s32);
extern s32 sMemCardEvent0;
extern s32 sMemCardEvent1;
extern s32 sMemCardEvent2;
extern s32 D_800D7698;
extern s32 D_800D7828;
extern s32 D_800D782C;
extern s32 D_800D7830;

/**
 * Polls three memory-card TestEvent handles with a timeout, returning the index of the first
 * signaled event (0/1/2) or 3 if none fire before the timeout expires.
 */
s32 waitMemCardEvent(void) {
    s32 count = 0x3D08F;
    for (; count != 0; count--) {
        if (TestEvent(sMemCardEvent0) != 0) return 0;
        if (TestEvent(sMemCardEvent1) != 0) return 1;
        if (TestEvent(sMemCardEvent2) != 0) return 2;
    }
    return 3;
}

s32 func_801C3C1C(void) {
    s32 count = 0x3D08F;
    do {
        if (TestEvent(D_800D7698) != 0) return 0;
        if (TestEvent(D_800D7828) != 0) return 1;
        if (TestEvent(D_800D782C) != 0) return 2;
        if (TestEvent(D_800D7830) != 0) return 3;
        count--;
    } while (count != 0);
    return 3;
}
