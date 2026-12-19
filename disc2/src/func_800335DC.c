/* identical to func_800335C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80032000(void);
extern void (*D_800A23E8[])(void);
extern u8 D_800DCBD6[];

void func_800335DC(void) {
    u8 *p;
    u8 *idx;
    void (**table)(void);

    p = D_800DCBD6;
    if (D_800A23E8[*p] != 0) {
        idx = p;
        table = D_800A23E8;
        do {
            table[*idx]();
            (*idx)++;
        } while (table[*idx] != 0);
    }
    func_80032000();
}
