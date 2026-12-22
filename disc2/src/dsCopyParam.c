/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Copies a 4-byte CD command parameter from src into dst. When src is NULL it only clears the first
 * byte at dst, and does nothing when dst is NULL too.
 */
void dsCopyParam(u8 *dst, u8 *src) {
    s32 i;
    u8 *dstCursor;
    u8 *srcCursor;
    u8 c;

    dstCursor = dst;
    srcCursor = src;
    if (srcCursor != NULL) {
        i = 0;
        if (dstCursor != NULL) {
            do {
                c = *srcCursor;
                srcCursor += 1;
                i += 1;
                *dstCursor = c;
                dstCursor += 1;
            } while (i < 4);
        }
    } else if (dstCursor != NULL) {
        *dstCursor = 0;
    }
}
