s32 func_800957CC(u8 *arg0);

/**
 * Formats the memory card in the given port using the PSX BIOS device name
 * and returns 0 on success.
 */
s32 formatMemoryCard(s32 port) {
    u8 buf[6] = "bu00:";

    buf[2] += port;
    return func_800957CC(buf) ^ 1;
}
