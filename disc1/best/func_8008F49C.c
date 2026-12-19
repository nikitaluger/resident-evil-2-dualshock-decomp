extern s32 D_8008F504[];
extern s32 D_800C3A4C;
void func_800957A4(void);
void func_80095694(void);
void func_800957B4(void);

void func_8008F49C(void) {
    s32 *src;
    s32 **table;
    s32 val;
    s32 *dst;

    D_800C3A4C = (s32)__builtin_return_address(0);
    func_800957A4();
    table = (s32 **)((s32 *(*)(void))0xB0)();
    dst = *(s32 **)dst;
    dst = (s32 *)((u8 *)table + 0x56);
    src = D_8008F504;
    do {
        val = *src;
        src++;
        dst++;
        *(dst - 1) = val;
    } while (src != &D_8008F504[4]);
    func_80095694();
    func_800957B4();
}
