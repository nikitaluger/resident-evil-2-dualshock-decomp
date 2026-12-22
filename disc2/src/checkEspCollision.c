/* identical to checkEspCollision in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char flg0;
    unsigned char pad1[0x17];
    short be18;
    unsigned char pad1A[0x1A];
    short x34;
    short x36;
    short x38;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern int gScaCollisionFlg;
void scaCheckCollision(int *, int, int, int);

/* Runs an SCA collision test against the ESP effect's position with radius 2; if anything collides, clears the effect's active flag and its BeHit flag. */ void checkEspCollision(void) {
    int pos[3];
    ESP_WORK *espWork;

    pos[0] = gEspWork->x34;
    pos[1] = gEspWork->x36;
    pos[2] = gEspWork->x38;
    scaCheckCollision(pos, 2, 0x2000, 0);
    if (gScaCollisionFlg != 0) {
        espWork = gEspWork;
        espWork->flg0 = 0;
        espWork->be18 = 0;
    }
}
