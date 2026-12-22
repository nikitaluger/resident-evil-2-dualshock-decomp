/* identical to func_8008CC8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8008CC78 (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA8];
    s32 value;
} Blob;

extern Blob gDoorViewAngle;

/**
 * Sets the CD sync callback slot to the given callback and returns the previous value.
 */
s32 cdSetSyncCallback(s32 callback) {
    s32 old = gDoorViewAngle.value;
    gDoorViewAngle.value = callback;
    return old;
}
