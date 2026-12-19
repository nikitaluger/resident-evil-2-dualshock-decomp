/* identical to func_8007AF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8007C5F0(s32, s16);
void func_80081EB4(void);
void func_80081EC4(void);
extern s32 D_800EA208[];

void func_8007AEF4(s16 arg0, s16 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = D_800EA208[arg0] + arg1 * 0xB0;
    if (((u32)arg2 & 0xFF) < 0x40) {
        func_80081EB4();
    } else {
        func_80081EC4();
    }
    *(s32 *)(temp_s0 + 0x90) = func_8007C5F0(arg0, arg1);
}
