extern s32 D_800C40AC[];
extern void checkVblankInterrupt(void);
extern void func_800962E0(void);

/**
 * Initializes the pad callback table, installing the pad handler and VBlank interrupt checker and
 * clearing unused slots.
 */
void initPadCallbackTable(void) {
    do { s32 *table = D_800C40AC; table[0] = (s32)func_800962E0; } while (0);
    D_800C40AC[1] = (s32)checkVblankInterrupt;
    D_800C40AC[-1] = 0;
    D_800C40AC[2] = 0;
}
