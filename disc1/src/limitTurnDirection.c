/**
 * Limits how far a direction may turn in one step and writes the result through pDir. If the remaining
 * angle difference is within one step it snaps to the target direction and returns 0; otherwise it
 * rotates one step toward the target and returns 1. Directions are 12-bit angles (0-4095).
 */
int limitTurnDirection(int targetDir, int currentDir, int maxStep, short *outDir) {
    int angleDiff;
    short newDir;

    newDir = (short) targetDir;
    angleDiff = (maxStep + (targetDir - currentDir)) & 0xFFF;
    if (angleDiff < ((short) maxStep << 1)) {
        *outDir = newDir;
        return 0;
    }
    currentDir = currentDir - maxStep;
    newDir = (short) currentDir;
    if ((unsigned int) angleDiff < 0x801) {
        newDir = (short) (currentDir + maxStep * 2);
    }
    *outDir = newDir;
    return 1;
}
