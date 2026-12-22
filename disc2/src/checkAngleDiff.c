/* identical to func_80046F44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Steps currentAngle toward targetAngle by step (in 12-bit angle units).
 * Writes the updated angle to outDir and returns 0 when the target is reached,
 * or 1 when still turning.
 */
int checkAngleDiff(int targetAngle, int currentAngle, int step, short *outDir) {
    int angDiff;
    short newDir;

    newDir = (short) targetAngle;
    angDiff = (step + (targetAngle - currentAngle)) & 0xFFF;
    if (angDiff < ((short) step << 1)) {
        *outDir = newDir;
        return 0;
    }
    currentAngle = currentAngle - step;
    newDir = (short) currentAngle;
    if ((unsigned int) angDiff < 0x801) {
        newDir = (short) (currentAngle + step * 2);
    }
    *outDir = newDir;
    return 1;
}
