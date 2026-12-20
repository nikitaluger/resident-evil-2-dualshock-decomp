void func_80081A00(s32 arg0, s32 arg1);
extern char D_800CBCD4[];
extern char D_800CBCED[];

void svmKeyOffNoiseVoice(u8 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 * 0x36;
    *(u16 *)(D_800CBCD4 + temp_v0) = 0;
    D_800CBCED[temp_v0] = 0;
    func_80081A00(0, 0xFFFFFF);
}
