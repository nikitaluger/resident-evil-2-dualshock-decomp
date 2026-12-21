extern char dieDemo[];

/**
 * Calls the current die-demo step handler from the function-pointer table at dieDemo+0x18, indexed by
 * the sequence state at 0x80193872. dieDemoTaskLoop calls it once per frame.
 */
void dieDemoDispatch(void) {
    ((void (**)(void))(dieDemo + 0x18))[*(u16 *)0x80193872]();
}
