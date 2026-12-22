/* identical to diedemoDispatchState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gDiedemoCamera[];

/* Runs the current death-demo state: reads the state index from the diedemo work word at 0x80193872 and tail-calls its handler from the table at gDiedemoCamera + 0x18. Called once per frame by the death-demo task, which owns the state transitions. */ void diedemoDispatchState(void) {
    ((void (**)(void))(gDiedemoCamera + 0x18))[*(u16 *)0x80193872]();
}
