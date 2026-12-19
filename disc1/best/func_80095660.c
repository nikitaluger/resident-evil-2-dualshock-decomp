extern u8 D_31FFFF;

void func_80095660(void) {
    u8 *p;

    p = &D_31FFFF;
  __repair_rows:
    if (p) {
        p--;
        goto __repair_rows;
    }
}
