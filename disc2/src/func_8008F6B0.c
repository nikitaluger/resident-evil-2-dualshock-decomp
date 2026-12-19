/* identical to func_8008F6F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80086B34(void);
void *func_8008F6B0(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 temp_v0;
    temp_v0 = func_80086B34();
    *(s16 *)((s8 *)arg0 + 0) = arg1;
    *(s16 *)((s8 *)arg0 + 2) = arg2;
    *(s16 *)((s8 *)arg0 + 4) = arg3;
    *(s16 *)((s8 *)arg0 + 0xC) = 0;
    *(s16 *)((s8 *)arg0 + 0xE) = 0;
    *(s16 *)((s8 *)arg0 + 0x10) = 0;
    *(s16 *)((s8 *)arg0 + 0x12) = 0;
    *(s8 *)((s8 *)arg0 + 0x19) = 0;
    *(s8 *)((s8 *)arg0 + 0x1A) = 0;
    *(s8 *)((s8 *)arg0 + 0x1B) = 0;
    *(s8 *)((s8 *)arg0 + 0x16) = 1;
    *(s16 *)((s8 *)arg0 + 6) = (s16) arg4;
    if (temp_v0 != 0) {
        *(s8 *)((s8 *)arg0 + 0x17) = arg4 < 0x121;
    } else {
        *(s8 *)((s8 *)arg0 + 0x17) = arg4 < 0x101;
    }
    *(s16 *)((s8 *)arg0 + 8) = arg1;
    *(s16 *)((s8 *)arg0 + 0xA) = arg2;
    *(s16 *)((s8 *)arg0 + 0x14) = 0xA;
    *(s8 *)((s8 *)arg0 + 0x18) = 0;
    return arg0;
}
