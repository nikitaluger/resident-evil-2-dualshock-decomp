/* identical to func_8008C0D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct U32S {
    s32 w;
} __attribute__((packed));

void *cdGetPos(void);

/**
 * Returns the current CD drive position. When outPos is non-NULL the position is also stored there and
 * outPos is returned, so callers can choose between a return value and an output slot.
 */
u32 *cdGetPosInto(u32 *outPos) {
    u32 *pos;

    if (outPos == NULL) {
        pos = cdGetPos();
    } else {
        *(struct U32S *)outPos = *(struct U32S *)cdGetPos();
        pos = outPos;
    }
    return pos;
}
