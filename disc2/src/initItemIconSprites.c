/* identical to func_80075A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_itemIconGridDesc[];
extern u8 D_800AB159[];
extern u8 D_800AB15A[];
extern u8 D_800AB15B[];
extern s8 g_itemIconTimer;
extern s16 g_itemIconW;
extern s16 g_itemIconH;
extern s16 g_itemIconX;
extern s16 g_itemIconY;

s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 computeClut(s32 arg0, s32 arg1);
void setPolyFt4(void *arg0);

/**
 * Initializes the item-screen icon sprites in the icon buffer: two 0x70x0x48 sprites sharing one CLUT
 * and, when drawGrid is set, two larger textured sprites plus an 8x2 grid of small ones sized from the
 * table at g_itemIconGridDesc. Finally resets the screen scroll and cursor-step globals.
 */
void initItemIconSprites(s32 arg0) {
    u8 *spr;
    
    s32 base_b1;
    s32 i;
    s32 v3;
    s32 __repair_v4_1;
    s32 v5;
s32 __repair_phase_v5;
    s32 drawGrid;
    s32 cellW;
    s32 spriteCode;

    drawGrid = arg0;
    __repair_phase_v5 = 0x8019C000;
    v5 = 2;
    i = 2;
    __repair_v4_1 = 4;
    v3 = 0x80;
    spr = (u8 *)0x8019C20E;
loop1:
    i--;
    *(u8 *)(spr - 0xB) = __repair_v4_1;
    *(u8 *)(spr - 0xA) = v3; *(u8 *)(spr - 9) = v3; *(u8 *)(spr - 8) = v3; *(u8 *)(spr - 7) = 0x66;
    *(u8 *)(spr - 2) = 0;
    *(u8 *)(spr - 1) = 0;
    *(s16 *)(spr + 2) = 0x70;
    *(s16 *)(spr + 4) = 0x48;
    *(s16 *)spr = computeClut(0, 0x1E8);
    spr += 0x14;
    if (i != 0) {
        goto loop1;
    }
    __repair_v4_1 = 0x8019C228;
    if (drawGrid != 0) {
        cellW = 0x70;
        v3 = 0x48;
        i = 0x80;
        spr = (u8 *)(__repair_phase_v5 + 0x16);
loop2:
        setPolyFt4((void *)__repair_phase_v5);
        *(u8 *)(spr - 0xF) |= 2;
        *(u8 *)(spr - 0xA) = 0;
        *(u8 *)(spr - 9) = 0;
        *(u8 *)(spr - 2) = cellW;
        *(u8 *)(spr - 1) = 0;
        *(u8 *)(spr + 6) = 0;
        *(u8 *)(spr + 7) = v3;
        *(u8 *)(spr + 0xE) = cellW;
        *(u8 *)(spr + 0xF) = v3;
        *(u8 *)(spr - 0x12) = i;
        *(u8 *)(spr - 0x11) = i;
        *(u8 *)(spr - 0x10) = i;
        *(s16 *)(spr - 8) = computeClut(0, 0x1E8);
        __repair_phase_v5 += 0x28;
        *(s16 *)spr = getTPage(1, 0, 0x1C0, 0x100);
        spr += 0x28;
        v5--;
        if (v5 != 0) {
            goto loop2;
        }
        spriteCode = 4;
        v5 = 0x64;
        v3 = 0x80;
        base_b1 = 0x20;
do {
        base_b1 -= 4;
        i = 2;
        spr = (u8 *)(__repair_v4_1 + 0xE);
loop3i:
        *(u8 *)(spr - 0xB) = spriteCode;
        *(u8 *)(spr - 7) = v5;
        *(u8 *)(spr - 0xA) = v3;
        *(u8 *)(spr - 9) = v3;
        *(u8 *)(spr - 8) = v3;
        *(u8 *)(spr - 2) = g_itemIconGridDesc[base_b1];
        *(u8 *)(spr - 1) = D_800AB159[base_b1];
        *(s16 *)(spr + 2) = D_800AB15A[base_b1];
        *(s16 *)(spr + 4) = D_800AB15B[base_b1];
        *(s16 *)spr = computeClut(0, 0x1E4);
        spr += 0x14;
        __repair_v4_1 += 0x14;
        i--;
        if (i != 0) {
            goto loop3i;
        }
        } while (base_b1 != 0);
        g_itemIconX = 0x10;
        g_itemIconY = 0xA;
        g_itemIconW = 0x70;
        g_itemIconH = 0x48;
        g_itemIconTimer = 0;
    }
}
