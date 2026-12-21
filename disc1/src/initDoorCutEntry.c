extern void *gCurrentRoom;
extern void *pEnemy;
extern s16 gCutNo;

/**
 * Initializes the current room cut entry for the door transition, clearing its
 * per-channel values, setting default color/range fields, and copying position
 * data from the current enemy object.
 */
void initDoorCutEntry(void) {
    s16 i;
    s16 j;
    u8 *p;
    u8 *q;
    s32 add_4;

    q = (u8 *)((*(s32 *)((u8 *)pEnemy + 0x198)) + 0x5A8);
    p = (u8 *)((*(s32 *)((u8 *)gCurrentRoom + 0x2C)) + (gCutNo * 0x28));

    p[0xF] = 0x80;
    p[0xE] = 0x80;
    p[0xD] = 0x80;

    for (i = 1; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            u8 *r = (u8 *)((i * 3) + (s32)p + 4);
            r[j] = 0;
        }
    }

    p[4] = 0x78;
    p[5] = 0x78;
    p[6] = 0x78;
    *(s16 *)(p + 0x22) = 0xFA0;
    p[1] = 0;
    *(s16 *)(p + 0x10) = *(s32 *)(q + 0x14);
    *(s16 *)(p + 0x12) = *(s32 *)(q + 0x18) - 0x190;
    *(s16 *)(p + 0x14) = *(s32 *)(q + 0x14);
}
