s32 biosFormat(u8 *path);

/**
 * Formats the memory card in the given slot. Builds the card device path
 * ("bu00:" for slot 0, "bu10:" for slot 1) and calls the BIOS format
 * routine; returns 0 on success and 1 on failure.
 */
s32 formatMemoryCard(s32 port) {
    u8 path[6] = "bu00:";

    path[2] += port;
    return biosFormat(path) ^ 1;
}
