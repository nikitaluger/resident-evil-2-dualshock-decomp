s32 isEventFlagSet(s32, u32);
s32 spawnEspEffect(s32, s16, s32, void *);
extern s32 Common_flg;
extern u8 gEspSlots;
typedef struct { u16 f0; u8 pad[122]; } Slot_800D8D08;
extern Slot_800D8D08 D_800D8D08[];
extern void *gEspCurrent;

/* One active effect-system spawner. */
typedef struct {
    s8 m0;
    s8 m1;
    char pad2[0x2];
    u16 size;
    char pad6[0xC];
    u16 tick;
    u16 life;
    char pad16[0x2];
    u16 prim;
    char pad1A[0x2];
    u8 m1C;
    char pad1D[0x5];
    s16 m22;
    char pad24[0x16];
    u16 m3A;
    char pad3C[0x30];
    s32 m6C;
} EspSpawner;

/* Head of an effect slot: same layout as Slot_800D8D08, prim is at 0x18. */
typedef struct {
    char pad0[0x4];
    u16 size;
    char pad6[0x12];
    u16 prim;
} EspSlotHead;

/**
 * Updates one effect-system spawner slot.
 *
 * While event flag 0x76 is set it counts the slot's life up to 91 frames and,
 * every 5 frames, spawns the next effect instance with a size shrunk to 80%,
 * copying the spawned slot's size and prim. Once the flag clears it marks the
 * slot inactive but keeps spawning. The slot's tick counter advances each call.
 */
void espSpawnerUpdate(void) {
    u16 frameCount;
    u32 spawnIdx;
    u32 spawnIdx2;
    void *temp_a0;
    EspSpawner *slot;
    u32 tmp;

    if (isEventFlagSet((s32) &Common_flg, 0x76U) != 0) {
        slot = (EspSpawner *)gEspCurrent;
        frameCount = slot->life + 1;
        slot->life = frameCount;
        if ((u32) (frameCount & 0xFFFF) >= 0x5B) {
            slot->m1 = 0;
            slot->m0 = 0;
            slot->prim = 0;
        } else if (!((slot->tick % 5) & 0xFFFF)) {
            slot->size = (u16) ((slot->size * 0x50) / 100);
            { u32 t1c = slot->m1C << 0x18; u32 t3a = slot->m3A | 0x10000; spawnIdx = spawnEspEffect(t1c | t3a, slot->m22, slot->m6C, (void *)((u8 *)slot + 0x2C)) & 0xFF; }
            if (spawnIdx < 0xFFU) {
                tmp = (u32) ((spawnIdx * 0x7C) + &gEspSlots);
                ((EspSlotHead *) tmp)->prim = 0xB803;
                ((EspSlotHead *) tmp)->size = (u16) (((EspSpawner *) gEspCurrent)->size);
            }
        }
    } else {
        slot = (EspSpawner *)gEspCurrent;
        slot->prim = 0x8000;
        if (!(tmp = slot->tick % 5)) {
            { u32 t1c = slot->m1C << 0x18; u32 t3a = slot->m3A | 0x10000; spawnIdx2 = spawnEspEffect(t1c | t3a, slot->m22, slot->m6C, (void *)((u8 *)slot + 0x2C)) & 0xFF; }
            if (spawnIdx2 < 0xFFU) {
                D_800D8D08[spawnIdx2].f0 = 0xB803;
            }
        }
    }
    ((EspSpawner *) gEspCurrent)->tick = (u16) (((EspSpawner *) gEspCurrent)->tick + 1);
}
