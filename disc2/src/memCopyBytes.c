/* identical to func_80076A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Copies count bytes from src to dst in forward order.
 */
void memCopyBytes(u8 *dst, u8 *src, s32 count) {
    u32 end;
    u8 *dstPtr;
    u8 *srcPtr;

    dstPtr = dst;
    srcPtr = src;
    end = dstPtr + count;
    do {
        *dstPtr = *srcPtr;
        dstPtr += 1;
        srcPtr += 1;
    } while ((u32) dstPtr < end);
}
