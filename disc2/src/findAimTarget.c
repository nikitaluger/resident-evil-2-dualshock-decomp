/* identical to func_80042144 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* cleaned from m2c draft */
extern u8 gGpuWork[];
extern u8 gActorCount;

typedef struct Entity {
    /* 0x000 */ s32 flags;
    /* 0x004 */ u8 pad04[0x34];
    /* 0x038 */ s32 x;
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ s32 z;
    /* 0x044 */ u8 pad44[0x40];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[4];
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ u8 pad90[0x7E];
    /* 0x10E */ u16 unk10E;
    /* 0x110 */ u8 pad110[0x46];
    /* 0x156 */ s16 unk156;
    /* 0x158 */ u8 pad158[0x40];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ u8 pad19C[0x18];
    /* 0x1B4 */ struct Entity *unk1B4;
    /* 0x1B8 */ u8 pad1B8[9];
    /* 0x1C1 */ u8 unk1C1;
} Entity;

s32 scaCheckLine(s32, s32 *, s32, s32);
u32 isqrt(s32);

/**
 * Scans the active actor list for entities that are visible in a straight line from the given entity,
 * measuring squared distance with isqrt, and stores the nearest one (preferring actors without the
 * 0x2000 flag) as its aim target in unk1B4. Returns 1 when a target was found, 0 otherwise.
 */
s32 findAimTarget(Entity *actor, u32 maxDist) {
    s32 sp10[3];
    s32 dx;
    s32 dz;
    u32 dist;
    u32 bestDist0;
    u32 bestDist1;
    Entity *target1;
    Entity **pActor;
    Entity *curActor;
    Entity *target0;
    u8 *gameWork;

    bestDist0 = 0x7FFFFFFF;
    target0 = NULL;
    bestDist1 = 0x7FFFFFFF;
    target1 = NULL;
    gameWork = gGpuWork;
    if (gActorCount != 0) {
        pActor = (Entity **)(gameWork + 0x3C34);
        if (maxDist != 0) {
            bestDist0 = maxDist;
        }
        do {
            curActor = *pActor;
            if ((curActor->flags & 1) && !(curActor->unk10E & 0xC000)) {
                dx = actor->x - curActor->x;
                dz = actor->z - curActor->z;
                dist = isqrt((dx * dx) + (dz * dz));
                sp10[0] = curActor->unk84;
                sp10[1] = *(s32 *)(((curActor->unk1C1 * 0xAC) + curActor->unk198) + 0x60);
                sp10[2] = curActor->unk8C;
                if ((curActor->unk156 >= 0) && (scaCheckLine(actor->unk198 + (actor->unk1C1 * 0xAC) + 0x5C, sp10, 0x80, 1) == 0)) {
                    if (!(curActor->unk10E & 0x2000)) {
                        if (dist < bestDist0) {
                            bestDist0 = dist;
                            target0 = curActor;
                        }
                    } else if (dist < bestDist1) {
                        bestDist1 = dist;
                        target1 = curActor;
                    }
                }
            }
            do {
                pActor++;
            } while (0);
        } while (pActor != *(Entity ***)(gameWork + 0x214C));
        if (target0 != NULL) {
            actor->unk1B4 = target0;
            return 1;
        }
        if (target1 != NULL) goto have_found1;
    }
    actor->unk1B4 = actor;
    return 0;
have_found1:
    actor->unk1B4 = target1;
    return 1;
}
