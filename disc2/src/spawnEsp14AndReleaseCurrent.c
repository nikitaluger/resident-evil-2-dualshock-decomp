/* identical to spawnEsp14AndReleaseCurrent in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[0x1A];
    short Pos_x;
    unsigned char pad36[4];
    unsigned short Mag;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern unsigned char gIdentityMatrix;

int spawnEsp(int, int, void *, void *);

/**
 * ESP routine helper: clears the current ESP work's routine state and active flag (releasing its
 * slot), then spawns effect 0x14 with the work's magnitude at its position, using the identity matrix.
 * Used by ESP routines that replace themselves with a spawned effect.
 */
void spawnEsp14AndReleaseCurrent(void) {
    ESP_WORK *esp;

    esp = gEspWork;
    esp->Routine1 = 0;
    esp->Routine0 = 0;
    esp->Be_flg = 0;
    spawnEsp(0x14000000 | gEspWork->Mag, 0, (void *) &gIdentityMatrix, (void *) &gEspWork->Pos_x);
}
