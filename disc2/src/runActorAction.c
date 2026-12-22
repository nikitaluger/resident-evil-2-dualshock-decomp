/* identical to func_80067004 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef void (*CODE_PTR)();

extern CODE_PTR gActorActionTable[24][8];

/**
 * Runs the action routine registered for an actor's type (byte 8) and action index (byte 5),
 * forwarding the animation bank and sequence numbers.
 */
void runActorAction(void *pActor, unsigned int kan, unsigned int seq) {
    gActorActionTable[*(unsigned char *) ((char *) pActor + 8)][*(unsigned char *) ((char *) pActor + 5)](pActor, kan, seq);
}
