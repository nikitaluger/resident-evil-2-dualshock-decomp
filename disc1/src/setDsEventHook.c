/* identical to setDsCommandHook (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA8];
    s32 value;
} Blob;

extern Blob D_800DCC04;

s32 setDsEventHook(s32 arg0) {
    s32 old = D_800DCC04.value;
    D_800DCC04.value = arg0;
    return old;
}
