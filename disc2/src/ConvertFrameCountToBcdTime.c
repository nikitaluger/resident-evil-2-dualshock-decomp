/* identical to func_8008BF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800872A8 (matched), with its names changed by decompdecomp */
/**
 * Converts a frame count to BCD time bytes (minutes, seconds, 75 Hz frames) after adding a 150-frame
 * offset, storing the result in outBcd and returning it.
 */
u8 *ConvertFrameCountToBcdTime(s32 frameCount, u8 *outBcd) {
    s32 seconds;
    s32 minutes;

    frameCount += 0x96;
    seconds = frameCount / 75;
    minutes = seconds / 60;
    outBcd[2] = ((frameCount % 75) / 10) * 16 + (frameCount % 75) % 10;
    seconds %= 60;
    outBcd[1] = (seconds / 10) * 16 + seconds % 10;
    outBcd[0] = (minutes / 10) * 16 + minutes % 10;
    return outBcd;
}
