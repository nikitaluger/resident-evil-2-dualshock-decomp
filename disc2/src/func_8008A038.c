/* identical to func_8008A080 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800C3E3C[];
extern u8 D_800C3E40[];
extern s32 D_800C3EBC[];
void func_8008BD40(u8 *arg0, s32 arg1);

void func_8008A038(s32 arg0, s32 arg1, s32 arg2) {
    s32 *idx_ptr;
    u8 *base;

    idx_ptr = D_800C3EBC;
    *(s32 *)(D_800C3E3C + *idx_ptr * 0x10) = arg0;
    *(s8 *)(D_800C3E40 + *idx_ptr * 0x10) = arg1;
    base = (u8 *)idx_ptr - 0x7B;
    func_8008BD40(base + *idx_ptr * 0x10, arg2);
    *idx_ptr += 1;
    if (*idx_ptr >= 8) {
        *idx_ptr = 0;
    }
}
