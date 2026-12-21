/* identical to func_80045C10 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gActorCount;
extern u8 gMotionWork[];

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

s32 getTurnDirection(void *, s32, s32, s32);
s32 scaCheckLine(s32, s32 *, s32, s32);

/**
 * Selects the next target actor for an enemy: it finds the enemy's current target in the global actor
 * list, then scans forward with wraparound for the last active, living actor that is visible
 * (line-of-sight), roughly in front of the enemy and not flagged 0xC000, storing it in unk1B4 (or the
 * enemy itself when nothing qualifies).
 */
void setEnemyTarget(Entity *arg0) {
    s32 sp10[3];
    Entity *cur;
    s32 i;
    s32 n;
    s32 activeCount;
    s32 targetIdx;
    s32 prevTargetIdx;
    s32 actorTotal;
    s32 startIdx;
    Entity **p;
    u8 *base;

    i = 2;
    n = gActorCount;
    activeCount = 0;
    targetIdx = 0;
    prevTargetIdx = 0;
    actorTotal = n;
    if (n == 0)
        goto block_21;
    cur = *(Entity **)(gMotionWork + i * 4);
    if (!(cur->flags & 1))
        goto loop_3;
    activeCount = 1;
    goto block_6;
loop_3:
    i++;
    if (n == 0)
        goto block_7;
    cur = *(Entity **)(gMotionWork + i * 4);
    if (!(cur->flags & 1))
        goto loop_3;
    activeCount++;
block_6:
    do { n--; } while (0);
    if (arg0->unk1B4 != cur)
        goto loop_3;
block_7:
    startIdx = i;
    i = startIdx + 1;
    if (actorTotal != activeCount)
        goto block_9;
    i = 2;
block_9:
    n = actorTotal;
    base = gMotionWork;
    p = (Entity **)(base + i * 4);
loop_10:
    cur = *p;
    if (!(cur->flags & 1))
        goto block_16;
    sp10[0] = cur->unk84;
    sp10[1] = *(s32 *)(((arg0->unk1C1 * 0xAC) + cur->unk198) + 0x60);
    sp10[2] = cur->unk8C;
    n--;
    if (cur->unk156 < 0)
        goto block_16;
    if (getTurnDirection(arg0, cur->x, cur->z, 0x400) != 0)
        goto block_16;
    if (scaCheckLine(arg0->unk198 + (arg0->unk1C1 * 0xAC) + 0x5C, sp10, 0x80, 1) != 0)
        goto block_16;
    if (cur->unk10E & 0xC000)
        goto block_16;
    prevTargetIdx = targetIdx;
    targetIdx = i;
block_16:
    if (p == *(Entity ***)(base - 0x1AE0)) {
        p = (Entity **)(base + 8);
        i = 2;
    } else {
        p++;
        i++;
    }
    if (n != 0)
        goto loop_10;
    if (targetIdx == 0) {
block_21:
        arg0->unk1B4 = arg0;
    } else {
        if (startIdx == targetIdx && prevTargetIdx != 0)
            targetIdx = prevTargetIdx;
        arg0->unk1B4 = *(Entity **)(gMotionWork + targetIdx * 4);
    }
}
