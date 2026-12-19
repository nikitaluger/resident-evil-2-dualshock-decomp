extern void func_800957A4(void);
extern void func_80095694(void);
extern s32 func_800954E4[];
extern s32 func_800954F8[];
extern void *jtbl_800C3A70;
extern s32 D_800C3A6C;

void func_8009553C() {
    int src_index;
    s32 *end;
    s32 *dst_1;
    s32 *dst_2;
    s32 tmp;
    void *bios;
    void *p;

    D_800C3A6C = (s32)__builtin_mips_live_return_address();
    func_800957A4();
    bios = ((void *(*)(s32))0xB0)(0x56);
    p = *(void **)((u8 *)bios + 0x18);
    tmp = *(volatile s32 *)((u8 *)p + 0x70) & 0xFFFF;
    tmp <<= 0x10;
    dst_1 = (s32 *)(tmp + (*(volatile s32 *)((u8 *)p + 0x74) & 0xFFFF));
    src_index = 0;
    do { do { end = func_800954F8; } while (0); } while (0);
    dst_2 = (s32 *)((u8 *)dst_1 + 0x28);
    do {
        tmp = func_800954E4[src_index];
        src_index++;
        dst_2++;
        *(dst_2 - 1) = tmp;
    } while ((func_800954E4 + src_index) != end);
    jtbl_800C3A70 = dst_2;
    func_80095694();
}
