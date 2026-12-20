extern u8 readMemoryCardDirectory[];
extern u8 checkMemoryCardFormat[];
extern u8 *pEnemy;
extern s8 gSelectMenuState;
extern u8 gSelectMenuFlags;

void applySelectMenuSelection(void) {
    u32 i;
    s8 *st;
    u8 *t1;
    u8 *base;
    u8 *t2;

    i = 0;
    st = &gSelectMenuState;
    t1 = readMemoryCardDirectory + 0xDC;
    base = pEnemy;
    t2 = checkMemoryCardFormat - 0xE8;
    base += 0x146;
    for (; i < 4; i++) {
        u8 *r = base + i * 0x248;
        u16 tmp16;
        u32 p;
        u32 q;
        p = *st * 16;
        p += (u32)t1;
        *(u32 *)(r + 0xAE) = *(u32 *)(p + i * 4);
        q = *st * 8;
        q += (u32)t2;
        tmp16 = *(u16 *)(q + i * 2);
        *(u16 *)r = 0;
        *(u16 *)(r + 0x18) = tmp16;
    }
    {
        u8 *q = &gSelectMenuFlags;
        u8 v = *q;
        ((u8 *)checkMemoryCardFormat)[0x42] = 0;
        *q = v | 1;
    }
}
