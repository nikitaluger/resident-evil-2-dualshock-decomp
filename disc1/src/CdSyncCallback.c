/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 gCdCommandStatus;
extern char gCdResult[];

/**
 * CD sync callback for read commands: copies the 8-byte CD response into gCdResult and records
 * completion in gCdCommandStatus (1 when the low byte of status is 2, the command-complete code,
 * otherwise 0).
 */
void CdSyncCallback(s32 status, s32 response) {
    s32 index;

    index = 7;
    do {
        *(gCdResult + index) = *(u8 *) (response + index);
    } while (index-- != 0);
    if ((status & 0xFF) == 2) {
        gCdCommandStatus = 1;
        return;
    }
    gCdCommandStatus = 0;
}

