typedef struct {
    u8 pad[0x1C];
    u8 *data;   /* 0x1C: current command stream position */
} SceTask;

typedef struct {
    u16 offX;   /* 0x00: shadow quad offset */
    u16 offZ;   /* 0x02 */
    u16 halfX;  /* 0x04: shadow quad half extents */
    u16 halfZ;  /* 0x06 */
} KageQuad;

extern u8 *gMotionWork;
extern u8 *g_pEnemy;
extern u8 *gDefaultTimer[];
void setKageColor(u32 *pKage, u32 color);

/** Kage (shadow) script command: picks the shadow work of the actor named by the
 * first parameter (player motion work, enemy, or a default-timer actor), sets its
 * colour from the next three bytes and its quad extents/offset from the rest,
 * then advances the command stream and returns 1. */
u32 sceExecKageCommand(SceTask *pSce) {
    KageQuad *pKage;
    u32 r;
    u32 g;
    u32 b;

    switch (pSce->data[1]) {
    case 1:
        pKage = (KageQuad *)*(u32 *)((u8 *)gMotionWork + 0x16C);
        break;
    case 2:
        pKage = (KageQuad *)*(u32 *)((u8 *)g_pEnemy + 0x16C);
        break;
    case 3:
        pKage = (KageQuad *)*(u32 *)((u8 *)gDefaultTimer[*(s8 *)(pSce->data + 2)] + 0x16C);
        break;
    }
    r = pSce->data[3];
    g = pSce->data[4];
    b = pSce->data[5];
    if (r & 0x80) {
        setKageColor((u32 *)pKage, r | (g << 8) | (b << 16));
    } else {
        setKageColor((u32 *)pKage, r | (g << 8) | (b << 16));
    }
    pKage->halfX = *(u16 *)(pSce->data + 6);
    pKage->halfZ = *(u16 *)(pSce->data + 8);
    pKage->offX = *(u16 *)(pSce->data + 10);
    pKage->offZ = *(u16 *)(pSce->data + 12);
    if (pKage->halfX) {
        pSce->data += 0xE;
        return 1;
    } else {
        pSce->data += 0xE;
        return 1;
    }
}
