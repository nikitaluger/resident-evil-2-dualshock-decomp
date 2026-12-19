/* Partial candidate from function #25769804545 in project #6; rechecked locally. */
extern s32 (*D_800C3974)();
extern s32 func_800974E4();
extern s32 func_80097538();

s32 func_8009744C(void *arg0, s32 arg1, s8 arg2) {
    s16 tmp;
    tmp = arg1;
    if (D_800C3974(arg0) == 0) {
        *(s8 *)((u8 *)arg0 + 0x46) = 1;
        *(void **)((u8 *)arg0 + 0x14) = (void *)func_800974E4;
        *(s8 *)((u8 *)arg0 + 0x51) = arg1;
        *(void **)((u8 *)arg0 + 0x18) = (void *)func_80097538;
        *(s8 *)((u8 *)arg0 + 0x52) = arg2;
        *(s8 *)((u8 *)arg0 + 0x53) = (s8)(((u8)tmp) == *(u8 *)((u8 *)arg0 + 0xE4));
        return 1;
    }
    return 0;
}
