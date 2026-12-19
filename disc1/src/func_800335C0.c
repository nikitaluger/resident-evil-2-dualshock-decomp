void func_80031FE4(void);
extern void (*D_800A242C[])(void);
extern u8 D_800DCC1E[];

void func_800335C0(void) {
    u8 *p;
    u8 *idx;
    void (**table)(void);

    p = D_800DCC1E;
    if (D_800A242C[*p] != 0) {
        idx = p;
        table = D_800A242C;
        do {
            table[*idx]();
            (*idx)++;
        } while (table[*idx] != 0);
    }
    func_80031FE4();
}
