/* identical to func_801952D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CE1E4[];
extern s32 D_80197050[];
extern u8 D_800CE598;
void func_8008F8D0(s32, s32);
void func_80195388(void);

void func_801952F0(void) {
    s32 *p1;
    s32 *p2;

    p1 = D_800CE1E4;
    p2 = D_80197050;
    func_8008F8D0(p1[0] + 4, (s32)((char *)p2[0] + ((D_800CE598 * 0x14) + 0x740)));
    func_8008F8D0(p1[0] + 4, (s32)((char *)p2[0] + ((D_800CE598 * 0xC) + 0x768)));
    func_80195388();
}
