/* identical to func_80063BEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80060650 (matched), with its names changed by decompdecomp */
void func_800654F0(void *arg0);
u32 func_80065868(void *arg0, u32 arg1);
extern void (*D_800A85F8[])(void *, u32, u32);
extern u8 D_800A8624[];
extern u8 D_800A862F;

void func_80060628(void *arg0, u32 arg1, u32 arg2) {
    u16 type_old;
    u32 type_bits;
    u16 flg;

    func_800654F0(arg0);
    if (D_800A862F == 0) {
        type_old = *(u16 *)((u8 *)arg0 + 0x10E) & 0xF;
        *(u16 *)((u8 *)arg0 + 0x10E) = *(u16 *)((u8 *)arg0 + 0x10E) & 0xFF00;
        type_bits = func_80065868(arg0, 3000);
        flg = *(u16 *)((u8 *)arg0 + 0x21C);
        *(u16 *)((u8 *)arg0 + 0x10E) |= (u16)type_bits;
        *(u16 *)((u8 *)arg0 + 0x21C) = flg & 0x7FFF;
        if (type_old != (*(u16 *)((u8 *)arg0 + 0x10E) & 0xF)) {
            flg &= 0x7FFC;
            *(u16 *)((u8 *)arg0 + 0x21C) = flg;
            *(u16 *)((u8 *)arg0 + 0x21C) = flg | D_800A8624[*(u16 *)((u8 *)arg0 + 0x10E) & 0xF] | 0x8000;
        }
        D_800A862F = 0xF;
    } else {
        D_800A862F--;
    }
    D_800A85F8[*(u16 *)((u8 *)arg0 + 0x10E) & 0xF](arg0, arg1, arg2);
}
