void requestEnemySoundEffect(u32 seNo, void *pEm);

/* Partial enemy work view: the queued sound command word. */
typedef struct {
    u8 pad00[0x178];
    u32 *pSoundCmd;  /* 0x178: bits 28-31 sound id, bit 27 request */
} EnemySoundCmd;

/* Requests the enemy sound effect queued in the command word, if its request
 * bit is set; the sound id is the word's top nibble. */
void requestQueuedEnemySound(EnemySoundCmd *pEm) {
    u32 cmd;

    cmd = *pEm->pSoundCmd;
    if (cmd & 0x08000000) {
        requestEnemySoundEffect(cmd >> 28, pEm);
    }
}
