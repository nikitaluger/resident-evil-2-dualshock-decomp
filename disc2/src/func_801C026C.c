/* adapted from similar verified C in func_801C026C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80090358(s32);
s32 func_80092F2C(s32);
s32 func_80092F3C(s32);
void func_80012FB8(u16, s32 *, s32, void *);
void func_8009061C(void *, s32);
extern s32 D_801BFA1C;
extern s8 D_801C4314;
extern u8 func_801C3A98[];

void func_801C026C(void *arg0, s32 *arg1) {
    u8 sp10[0x18];
    void *temp_v0;

    func_80012FB8(*(u16 *)(&func_801C3A98[0x98 + D_801C4314 * 2]), arg1, 0, &D_801BFA1C);
    func_80092F2C((s32)arg1 + *(s32 *)((u8 *)arg1 + *arg1 + 0xC));
    temp_v0 = (void *)func_80092F3C((s32)sp10);

    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 0) = (*(u8 *)((u8 *)arg0 + 0x104) << 6) - 0x39C;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 2) = 0xE0;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 4) = 0x1C;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 6) = 0x20;
    func_8009061C(*(void **)((u8 *)temp_v0 + 0xC), *(s32 *)((u8 *)temp_v0 + 0x10));
    func_80090358(0);

    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 0) = 0xF0;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 2) = *(u8 *)((u8 *)arg0 + 0x105) + 0x1E1;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 4) = 0x10;
    func_8009061C(*(void **)((u8 *)temp_v0 + 4), *(s32 *)((u8 *)temp_v0 + 8));
    func_80090358(0);
}
