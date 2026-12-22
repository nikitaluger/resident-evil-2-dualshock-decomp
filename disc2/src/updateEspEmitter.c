s32 checkBitFlag(s32, u32);
s32 spawnEsp(s32, s16, s32, void *);
extern s32 gCommonFlags;
extern u8 gEspWorkArray;
typedef struct { u16 f0; u8 pad[122]; } EspSlot;
extern EspSlot D_800D8CC0[];
extern void *gEspWork;

/* One ESP emitter's state. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 state;           /* 0x01 */
    char pad2[0x2];
    u16 size;           /* 0x04: scaled down on each spawn wave */
    char pad6[0xC];
    u16 frame;          /* 0x12: free-running frame counter */
    u16 life;           /* 0x14: wave counter, resets the emitter at 0x5B */
    char pad16[0x2];
    u16 flags;          /* 0x18 */
    char pad1A[0x2];
    u8 idByte;          /* 0x1C: upper byte of the particle id */
    char pad1D[0x5];
    s16 angle;          /* 0x22 */
    char pad24[0x16];
    u16 spawnFlags;     /* 0x3A: lower bits of the particle id */
    char pad3C[0x30];
    s32 param;          /* 0x6C */
} EspEmitter;

/* View of a spawned ESP slot. */
typedef struct {
    char pad0[0x4];
    u16 size;           /* 0x04 */
    char pad6[0x12];
    u16 flags;          /* 0x18 */
} EspSlotView;

/**
 * Updates one ESP particle emitter.  When system flag 0x76 is set it advances a
 * wave counter; every 5 frames it shrinks the emitter and spawns a particle,
 * updating the new slot's attributes.  When the flag is clear it marks the
 * emitter and spawns every 5 frames without shrinking.  The wave counter resets
 * at 0x5B, and the frame counter is bumped at the end.
 */
void updateEspEmitter(void) {
    u16 counter;
    u32 slotIndex;
    u32 slotIndex2;
    EspEmitter *p;
    u32 tmp;

    if (checkBitFlag((s32) &gCommonFlags, 0x76U) != 0) {
        p = (EspEmitter *)gEspWork;
        counter = p->life + 1;
        p->life = counter;
        if ((u32) (counter & 0xFFFF) >= 0x5B) {
            p->state = 0;
            p->active = 0;
            p->flags = 0;
        } else if (!((p->frame % 5) & 0xFFFF)) {
            p->size = (u16) ((p->size * 0x50) / 100);
            { u32 idHigh = p->idByte << 0x18; u32 idLow = p->spawnFlags | 0x10000; slotIndex = spawnEsp(idHigh | idLow, p->angle, p->param, (void *)((u8 *)p + 0x2C)) & 0xFF; }
            if (slotIndex < 0xFFU) {
                tmp = (u32) ((slotIndex * 0x7C) + &gEspWorkArray);
                ((EspSlotView *) tmp)->flags = 0xB803;
                ((EspSlotView *) tmp)->size = (u16) (((EspEmitter *) gEspWork)->size);
            }
        }
    } else {
        p = (EspEmitter *)gEspWork;
        p->flags = 0x8000;
        if (!(tmp = p->frame % 5)) {
            { u32 idHigh = p->idByte << 0x18; u32 idLow = p->spawnFlags | 0x10000; slotIndex2 = spawnEsp(idHigh | idLow, p->angle, p->param, (void *)((u8 *)p + 0x2C)) & 0xFF; }
            if (slotIndex2 < 0xFFU) {
                D_800D8CC0[slotIndex2].f0 = 0xB803;
            }
        }
    }
    ((EspEmitter *) gEspWork)->frame = (u16) (((EspEmitter *) gEspWork)->frame + 1);
}
