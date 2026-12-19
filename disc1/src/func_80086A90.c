extern volatile s32 *D_800ACD08;
extern s32 D_800ACD0C[];

s32 func_80086A90(s32 arg0, s32 arg1) {
    s32 old = D_800ACD0C[arg0];
    if (arg1 != old) {
        if (arg1 != 0) {
            D_800ACD0C[arg0] = arg1;
            *D_800ACD08 = (*D_800ACD08 & 0xFFFFFF) | 0x800000 | (1 << (arg0 + 0x10));
        } else {
            D_800ACD0C[arg0] = 0;
            *D_800ACD08 = ((*D_800ACD08 & 0xFFFFFF) | 0x800000) & ~(1 << (arg0 + 0x10));
        }
    }
    return old;
}
