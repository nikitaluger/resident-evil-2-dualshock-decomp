/* identical to func_80047664 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s32 state;
    /* 0x008 */ u8 pad08[0x30];
    /* 0x038 */ s32 x;
    /* 0x03C */ s32 y;
    /* 0x040 */ s32 z;
    /* 0x044 */ u8 pad44[0x54];
    /* 0x098 */ s16 h1;
    /* 0x09A */ u8 pad9A[0x04];
    /* 0x09E */ u16 h2;
    /* 0x0A0 */ u8 padA0[0x6E];
    /* 0x10E */ u16 flags10E;
    /* 0x110 */ u8 pad110[0x46];
    /* 0x156 */ u16 hp;
    /* 0x158 */ u8 pad158[0x78];
    /* 0x1D0 */ u16 flags1D0;
    /* 0x1D2 */ u8 pad1D2;
    /* 0x1D3 */ u8 flags1D3;
} ENTITY;

extern s32 gGameStatusFlag[];
extern u16 gEnemyNeckLife[];

s32 damagePlayer(s32, s32);
u32 isqrt(u32);

/**
 * Checks whether an attack point hits an active entity: walks the 1-2 entity slots, skipping entities
 * that are inactive, invulnerable, dead or not hittable, then requires vertical overlap with pos and a
 * horizontal distance under range. On a hit it records the entity and applies damage (the player
 * through damagePlayer, which can kill it; other entities lose hp and also decrement the shared HP
 * counter). Returns the entity that was hit, or NULL.
 */
ENTITY *checkEntityHit(VECTOR *pos, u32 range, s32 damage) {
    ENTITY **slot;
    ENTITY *ent;
    ENTITY *found;
    s32 idx;
    s32 count;
    s32 dx;
    s32 dz;
    u16 *sharedHp;

    found = NULL;
    idx = 0;
    count = 1;
    if (gGameStatusFlag[0] & 0x10000000) {
        count = 2;
    }
    slot = (ENTITY **)(gGameStatusFlag + 0x8F);
    do {
        ent = *slot;
        if (!(ent->flags & 1)) {
            slot++;
            idx++;
            continue;
        } else if (ent->flags1D3 != 0) {
            slot++;
            idx++;
            continue;
        } else if ((s16)ent->hp < 0) {
            slot++;
            idx++;
            continue;
        } else if ((ent->flags10E & 0xC000)) {
            slot++;
            idx++;
            continue;
        }
        ent->flags1D0 &= 0xFF00;
        if ((u32)(ent->y + ent->h1 + ent->h2 - pos->y) < (u32)(ent->h2 * 2)) {
            dx = pos->x - ent->x;
            dz = pos->z - ent->z;
            if (isqrt(dx * dx + dz * dz) < range) {
                found = ent;
                found->state = 2;
                if (idx != 0) {
                    found->hp -= damage;
                    sharedHp = gEnemyNeckLife;
                    *sharedHp -= damage;
                    if ((s16)found->hp < 0) {
                        found->state = 3;
                    }
                } else if (damagePlayer(damage, 0) == 2) {
                    found->state = 3;
                }
            }
        }
        idx++;
        slot++;
    } while (--count != 0);
    return found;
}
