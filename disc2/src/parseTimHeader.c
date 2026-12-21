s32 getDebugLevel(void);
s32 biosPrintf(s32 *format, u32 value);
extern s32 gTimIdFormat;
extern s32 gTimModeFormat;
extern s32 gTimAddrFormat;

/**
 * Parses the header of a TIM image and records where its blocks are: the
 * mode/CLUT-present word goes to timInfo[0], then timInfo[1..2] receive the CLUT
 * header and data pointers and timInfo[3..4] the image header and data pointers.
 * Returns the total TIM size in 32-bit words, or -1 when the magic does not match.
 */
s32 parseTimHeader(u32 *timData, u32 *timInfo) {
    s32 clutWords;
    u32 imageWords;

    if (*timData++ != 0x10) {
        return -1;
    }
    timInfo[0] = *timData++;
    if (getDebugLevel() == 2) {
        biosPrintf(&gTimIdFormat, 0x10);
    }
    if (getDebugLevel() == 2) {
        biosPrintf(&gTimModeFormat, timInfo[0]);
    }
    if (getDebugLevel() == 2) {
        biosPrintf(&gTimAddrFormat, (u32) timData);
    }
    if (timInfo[0] & 8) {   /* bit 3: CLUT block present */
        clutWords = *timData >> 2;
        timInfo[1] = (u32) (timData + 1);
        timInfo[2] = (u32) (timData + 3);
        timData += clutWords;
    } else {
        clutWords = 0;
        timInfo[1] = 0;
        timInfo[2] = 0;
    }
    imageWords = *timData;
    timInfo[3] = (u32) (timData + 1);
    timInfo[4] = (u32) (timData + 3);
    imageWords >>= 2;
    imageWords += 2;
    return clutWords + imageWords;
}
