/* identical to func_8007C4F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800EA208[];
void func_8008270C(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80082C90(s16 arg0, u8 arg1, u8 arg2, s32 arg3);

void func_8007C4AC(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    u8 *score;
    u16 velocity;
    u8 ch;
    u8 pan;
    u8 *temp_a2;

    score = (u8 *)(*(s32 *)((char *)D_800EA208 + ((arg0 << 0x10) >> 0xE)) + arg1 * 0xB0);
    velocity = (u8)arg3;
    ch = score[0x17];
    temp_a2 = score + ch;
    pan = temp_a2[0x27];
    if (arg3 & 0xFF) {
        if (((*(s16 *)(score + 0x80) >> ch) & 1) == 0) {
            func_8008270C((s16)(arg0 | (arg1 << 8)), score[0x26], temp_a2[0x37], arg2 & 0xFF, velocity, pan);
        }
    } else {
        func_80082C90((s16)(arg0 | (arg1 << 8)), score[0x26], temp_a2[0x37], arg2 & 0xFF);
    }
}
