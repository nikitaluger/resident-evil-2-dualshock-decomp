extern u8 gCdAsyncSlots[];
extern u8 D_800D76B0[];
extern u8 D_800D76E8[];
extern u8 D_800D76B4[];
extern u8 D_800D7734[];
extern u8 D_800D77B4[];
s32 func_80095844();

void func_80031CC0(void) {
    s32 i;
    s32 off;
    s32 p_off;
    s32 flag;
    u8 *base;
    u8 *p;

    base = (u8 *)0x100;
    i = 0;
    flag = 0x404;
    p_off = 0xC0;
    off = 0;
    for (; i < 3; i++) {
        *(u16 *)(gCdAsyncSlots + off) = 0;
        p = (u8 *)(*(u32 *)(base + 0x10) + p_off);
        p_off += 0xC0;
        *(u8 **)(D_800D76B0 + off) = p;
        *(u32 *)(p + 0x94) = flag;
        *(u8 **)(D_800D76E8 + off) = (u8 *)func_80095844();
        off += 0x80;
    }
    *(u32 *)D_800D76B4 = 0x801FFB00;
    *(u32 *)D_800D7734 = 0x801FF400;
    *(u32 *)D_800D77B4 = 0x801FED00;
}
