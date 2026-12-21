/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 getCdCmdCount(void); /* matched callee */
/**
 * No-arg wrapper entry point that calls getCdCmdCount() and discards the result. Used as a callable
 * thunk (no direct callers).
 */
void callGetCdCmdCount(void) {
    getCdCmdCount();
}
