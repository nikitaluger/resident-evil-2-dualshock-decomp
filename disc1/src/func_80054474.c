extern s16 D_800D47EC[];

u32 func_80054474(u8 *pSce) {
    s32 Cmp_val;
    s32 Var_val;
    u32 Cmp_word;
    u8 *pData;
    u32 Var_no;

    pData = *(u8 **)(pSce + 0x1C);
    Cmp_word = *(u16 *)(pData + 2);
    Cmp_val = *(s16 *)(pData + 4);
    *(u8 **)(pSce + 0x1C) = pData + 6;
    Var_no = Cmp_word & 0xFF;
    Var_val = D_800D47EC[Var_no];
    switch (Cmp_word >> 8) {
    case 0:
        return Var_val == Cmp_val;
    case 1:
        return Cmp_val < Var_val;
    case 2:
        return (Var_val < Cmp_val) ^ 1;
    case 3:
        return Var_val < Cmp_val;
    case 4:
        return (Cmp_val < Var_val) ^ 1;
    case 5:
        return Var_val != Cmp_val;
    case 6:
        return (Var_val & Cmp_val) != 0;
    }
}
