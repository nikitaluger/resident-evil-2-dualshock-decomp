/* identical to func_8008CC8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8008CC78 (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA8];
    s32 value;
} Blob;

extern Blob D_800DCBB8;

s32 func_8008CC30(s32 arg0) {
    s32 old = D_800DCBB8.value;
    D_800DCBB8.value = arg0;
    return old;
}
