extern s32 gPadCallbackTable[];
extern void checkVblankInterrupt(void);
extern void func_800962E0(void);

/**
 * Initializes the pad callback table, installing the pad handler and VBlank interrupt checker and
 * clearing unused slots.
 */
void initPadCallbackTable(void) {
    do { s32 *table = gPadCallbackTable; table[0] = (s32)func_800962E0; } while (0);
    gPadCallbackTable[1] = (s32)checkVblankInterrupt;
    gPadCallbackTable[-1] = 0;
    gPadCallbackTable[2] = 0;
}
