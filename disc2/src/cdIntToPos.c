/* identical to func_8008BF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800872A8 (matched), with its names changed by decompdecomp */
/**
 * Converts a CD sector count into a BCD minute:second:frame position. It adds the 150-sector lead-in,
 * then writes minutes, seconds and frames into pos[0..2] and returns pos.
 */
u8 *cdIntToPos(s32 sectorCount, u8 *pos) {
    s32 totalSeconds;
    s32 minutes;

    sectorCount += 0x96;
    totalSeconds = sectorCount / 75;
    minutes = totalSeconds / 60;
    pos[2] = ((sectorCount % 75) / 10) * 16 + (sectorCount % 75) % 10;
    totalSeconds %= 60;
    pos[1] = (totalSeconds / 10) * 16 + totalSeconds % 10;
    pos[0] = (minutes / 10) * 16 + minutes % 10;
    return pos;
}
