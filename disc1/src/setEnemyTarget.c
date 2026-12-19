extern u8 D_800CFBF3;
extern u8 D_800CFE14[];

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
s32 Sca_ck_line(s32, s32 *, s32, s32);

/**
 * Scans active entities to pick a visible target for this entity, preferring a valid line-of-sight
 * candidate and storing it in the entity target field.
 */
void setEnemyTarget(Entity *self) {
    s32 targetPos[3];
    Entity *candidate;
    s32 idx;
    s32 remaining;
    s32 targetCount;
    s32 selectedIdx;
    s32 prevSelectedIdx;
    s32 totalCount;
    s32 currentIdx;
    Entity **entPtr;
    u8 *entTable;

    idx = 2;
    remaining = D_800CFBF3;
    targetCount = 0;
    selectedIdx = 0;
    prevSelectedIdx = 0;
    totalCount = remaining;
    if (remaining == 0)
        goto block_21;
    candidate = *(Entity **)(D_800CFE14 + idx * 4);
    if (!(candidate->flags & 1))
        goto loop_3;
    targetCount = 1;
    goto block_6;
loop_3:
    idx++;
    if (remaining == 0)
        goto block_7;
    candidate = *(Entity **)(D_800CFE14 + idx * 4);
    if (!(candidate->flags & 1))
        goto loop_3;
    targetCount++;
block_6:
    do { remaining--; } while (0);
    if (self->unk1B4 != candidate)
        goto loop_3;
block_7:
    currentIdx = idx;
    idx = currentIdx + 1;
    if (totalCount != targetCount)
        goto block_9;
    idx = 2;
block_9:
    remaining = totalCount;
    entTable = D_800CFE14;
    entPtr = (Entity **)(entTable + idx * 4);
loop_10:
    candidate = *entPtr;
    if (!(candidate->flags & 1))
        goto block_16;
    targetPos[0] = candidate->unk84;
    targetPos[1] = *(s32 *)(((self->unk1C1 * 0xAC) + candidate->unk198) + 0x60);
    targetPos[2] = candidate->unk8C;
    remaining--;
    if (candidate->unk156 < 0)
        goto block_16;
    if (getTurnDirection(self, candidate->x, candidate->z, 0x400) != 0)
        goto block_16;
    if (Sca_ck_line(self->unk198 + (self->unk1C1 * 0xAC) + 0x5C, targetPos, 0x80, 1) != 0)
        goto block_16;
    if (candidate->unk10E & 0xC000)
        goto block_16;
    prevSelectedIdx = selectedIdx;
    selectedIdx = idx;
block_16:
    if (entPtr == *(Entity ***)(entTable - 0x1AE0)) {
        entPtr = (Entity **)(entTable + 8);
        idx = 2;
    } else {
        entPtr++;
        idx++;
    }
    if (remaining != 0)
        goto loop_10;
    if (selectedIdx == 0) {
block_21:
        self->unk1B4 = self;
    } else {
        if (currentIdx == selectedIdx && prevSelectedIdx != 0)
            selectedIdx = prevSelectedIdx;
        self->unk1B4 = *(Entity **)(D_800CFE14 + selectedIdx * 4);
    }
}
