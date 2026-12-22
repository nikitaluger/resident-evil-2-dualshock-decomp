/* identical to func_8001A9BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x68];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad6E[0x94 - 0x6E];
    void *pOya_parts;
} PARTS_W;

typedef struct {
    unsigned char pad[0x74];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad7A[0x198 - 0x7A];
    void *pSin_parts_ptr;
} ENEMY_WORK;

/**
 * Starts from the enemy's Cdir direction and adds every part's Cdir up the
 * parent-parts chain (pOya_parts) until the root part is reached, storing the
 * summed direction in out.
 */
void accumulatePartDirectionChain(ENEMY_WORK *enemy, PARTS_W *part, SVECTOR *out) {
    out->vx = enemy->Cdir_x;
    out->vy = enemy->Cdir_y;
    out->vz = enemy->Cdir_z;
    for (;;) {
        out->vx += part->Cdir_x;
        out->vy += part->Cdir_y;
        out->vz += part->Cdir_z;
        if (part == enemy->pSin_parts_ptr) {
            break;
        }
        part = (PARTS_W *) part->pOya_parts;
    }
}
