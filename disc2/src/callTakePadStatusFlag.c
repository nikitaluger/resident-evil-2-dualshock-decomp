s32 takePadStatusFlag(void);

/**
 * Thin wrapper that returns takePadStatusFlag(), which reads and clears the pad status flag.
 */
s32 callTakePadStatusFlag(void) {
    return takePadStatusFlag();
}
