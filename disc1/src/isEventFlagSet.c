/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Tests one bit of an event-flag array: loads flagBase[(bit>>5)] and masks bit (bit&31); callers pass Common_flg as the flag array. */ s32 isEventFlagSet(s32 flagBase, u32 bit) {
    return *(s32 *)(((bit >> 5) * 4) + flagBase) & (0x80000000U >> (bit & 0x1F));
}
