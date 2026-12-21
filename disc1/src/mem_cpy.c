/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Copies size bytes from src to dst in ascending order.
 */
void mem_cpy(u8 *dst, u8 *src, s32 size) {
    u32 end;
    u8 *dstPtr;
    u8 *srcPtr;

    dstPtr = dst;
    srcPtr = src;
    end = dstPtr + size;
    do {
        *dstPtr = *srcPtr;
        dstPtr += 1;
        srcPtr += 1;
    } while ((u32) dstPtr < end);
}
