extern void func_800957A4(void);
extern void func_80095694(void);
extern s32 D_800C3A6C;
extern s32 func_800955C4[5];

typedef struct {
    u8 pad[0x16C];
    u8 *unk16C;
} KernelBlock;

void func_800955F4(void) {
    u8 *p;
    s32 *src;
    s32 *end;
    s32 tmp;
    s32 *dst;
    s32 *temp;

    func_800957A4();
    do { p = ((KernelBlock *(*)(void))0xB0)()->unk16C; } while (0);
    temp = (s32 *)(p + 0x57);
    src = temp;
    dst = func_800955C4;
    do {
        end = func_800955C4 + 4;
    } while (0);
    do {
        tmp = *dst;
        *dst++ = *src;
        *src++ = tmp;
    } while (dst != end);
    func_80095694();
}
