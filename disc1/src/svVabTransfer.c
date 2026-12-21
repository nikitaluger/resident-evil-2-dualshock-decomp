extern u8 gSvVabUsed[];
void spuSetInTransfer(s32 inTransfer);

/**
 * Starts the SPU transfer of an opened VAB slot: when the slot is ready (state 2),
 * marks the SPU as transferring, sets the slot busy (1) and returns the slot id;
 * otherwise returns -1 so the caller retries.
 */
s16 svVabTransfer(s16 vabId) {
    if ((vabId >= 0 && vabId < 0x11) && (gSvVabUsed[vabId] == 2)) {
        spuSetInTransfer(0);
        gSvVabUsed[vabId] = 1;
        return vabId;
    }
    return -1;
}
