typedef struct {
    u8 pad[0xA8];
    s32 value;
} Blob;

extern Blob D_800DCC00;

s32 setDsCommandHook(s32 arg0) {
    s32 old = D_800DCC00.value;
    D_800DCC00.value = arg0;
    return old;
}
