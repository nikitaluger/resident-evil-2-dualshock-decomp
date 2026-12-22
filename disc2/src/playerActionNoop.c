/* identical to roomSetupPlaceholder (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Empty player-action handler: a no-op entry in gPlayerActionTable that returns immediately when
 * dispatched. It is an unused action slot between the runActorMotionSequence runners and
 * updatePlayerClimbState.
 */
void playerActionNoop(void) {

}
