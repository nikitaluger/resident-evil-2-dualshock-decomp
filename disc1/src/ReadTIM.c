s32 readTimHeader(s32, s32);
extern s32 gTimReadPtr;

s32 ReadTIM(s32 arg0) {
    s32 headerWords;

    headerWords = readTimHeader(gTimReadPtr, arg0);
    if (headerWords == -1) {
        return 0;
    }
    gTimReadPtr += headerWords * 4;
    return arg0;
}
