/* identical to roomSetupPlaceholder (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Empty default callback for the model-parts work: initModelParts and initJointModelParts install its
 * address next to the real draw callback (drawPartsModel or renderJointPart). It does nothing when
 * invoked, serving as a safe placeholder handler.
 */
void noopCallback(void) {

}
