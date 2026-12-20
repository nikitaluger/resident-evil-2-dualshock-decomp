/* identical to cdIntToBcdPos (matched), with its names changed by decompdecomp */
/**
 * Converts a frame count (biased by 150 frames) into a binary-coded-decimal timecode at 75 fps:
 * minutes, seconds and frames are written into timecode[0], [1] and [2]. Returns the timecode buffer.
 */
u8 *framesToTimecode(s32 frames, u8 *timecode) {
    s32 seconds;
    s32 minutes;

    frames += 0x96;
    seconds = frames / 75;
    minutes = seconds / 60;
    timecode[2] = ((frames % 75) / 10) * 16 + (frames % 75) % 10;
    seconds %= 60;
    timecode[1] = (seconds / 10) * 16 + seconds % 10;
    timecode[0] = (minutes / 10) * 16 + minutes % 10;
    return timecode;
}
