/* identical to func_80031CC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D765C[];
extern u8 D_800D7668[];
extern u8 D_800D76A0[];
extern u8 D_800D766C[];
extern u8 D_800D76EC[];
extern u8 D_800D776C[];
s32 func_800957FC();

void func_80031CDC(void) {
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
        *(u16 *)(D_800D765C + off) = 0;
        p = (u8 *)(*(u32 *)(base + 0x10) + p_off);
        p_off += 0xC0;
        *(u8 **)(D_800D7668 + off) = p;
        *(u32 *)(p + 0x94) = flag;
        *(u8 **)(D_800D76A0 + off) = (u8 *)func_800957FC();
        off += 0x80;
    }
    *(u32 *)D_800D766C = 0x801FFB00;
    *(u32 *)D_800D76EC = 0x801FF400;
    *(u32 *)D_800D776C = 0x801FED00;
}
