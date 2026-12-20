/**
 * Converts a logical CD sector count to a 3-byte BCD time (minutes, seconds, sectors) by adding the
 * 150-sector pregap and writing the result to the output buffer.
 */
u8 *cdIntToBcdPos(s32 sectors, u8 *bcd) {
    s32 secs;
    s32 mins;

    sectors += 0x96;
    secs = sectors / 75;
    mins = secs / 60;
    bcd[2] = ((sectors % 75) / 10) * 16 + (sectors % 75) % 10;
    secs %= 60;
    bcd[1] = (secs / 10) * 16 + secs % 10;
    bcd[0] = (mins / 10) * 16 + mins % 10;
    return bcd;
}
