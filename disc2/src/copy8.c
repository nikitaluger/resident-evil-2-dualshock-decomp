/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Copies 8 bytes from src to dst when both pointers are non-null; if src is null and dst is non-null,
 * clears dst[0].
 */
void copy8(u8 *dst, u8 *src) {
    s32 i;
    u8 *dstPtr;
    u8 *srcPtr;
    u8 b;

    dstPtr = dst;
    srcPtr = src;
    if (srcPtr != NULL) {
        i = 0;
        if (dstPtr != NULL) {
            do {
                b = *srcPtr;
                srcPtr += 1;
                i += 1;
                *dstPtr = b;
                dstPtr += 1;
            } while (i < 8);
        }
    } else if (dstPtr != NULL) {
        *dstPtr = 0;
    }
}
