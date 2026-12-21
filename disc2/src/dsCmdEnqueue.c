extern u8 dsCmdIds[];
extern u8 dsCmdFlags[];
extern s32 dsCmdQueueIdx[];
void copy8(u8 *arg0, s32 arg1);

/** Appends a CD command to the 8-slot ring: stores the command id, the event and a copy of the
 *  8-byte data payload, then advances the write index with wrap at 8. */
void dsCmdEnqueue(s32 arg0, s32 arg1, s32 arg2) {
    s32 *idx;
    u8 *base;

    idx = dsCmdQueueIdx;
    *(s32 *)(dsCmdIds + *idx * 0x10) = arg0;
    *(s8 *)(dsCmdFlags + *idx * 0x10) = arg1;
    base = (u8 *)idx - 0x7B;
    copy8(base + *idx * 0x10, arg2);
    *idx += 1;
    if (*idx >= 8) {
        *idx = 0;
    }
}
