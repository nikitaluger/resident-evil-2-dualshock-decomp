extern void (*D_8009A7B4[])(void);

void func_80013BC4(void) {
    void (**var_s0)(void);
    void (*temp_v0)(void);

    if (D_8009A7B4[0] != NULL) {
        var_s0 = D_8009A7B4;
        do {
            temp_v0 = *var_s0;
            var_s0++;
            temp_v0();
        } while (*var_s0 != NULL);
    }
}
