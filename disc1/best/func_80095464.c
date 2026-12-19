extern s32 D_800954CC[];
extern s32 D_800954D8[];
extern void func_800957A4(void);
extern void func_80095694(void);
extern void func_800957B4(void);

void func_80095464(void) {
    s32 *src = D_800954CC;
    s32 *end = D_800954D8;
    s32 *dst;

    func_800957A4();
    dst = (s32 *)(*(s32 **)((*(s32 **(*)(void))0xB0)() + 0x18)) + 0x1B;
    do {
        *++dst = *src++;
    } while (src != end);
    func_80095694();
    func_800957B4();
}
