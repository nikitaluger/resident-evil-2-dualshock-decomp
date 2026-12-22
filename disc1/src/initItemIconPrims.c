extern u8 gItemIconSprtTable[];
extern u8 D_800AB19D[];
extern u8 D_800AB19E[];
extern u8 D_800AB19F[];
extern s8 gItemIconTimer;
extern s16 Item_icon_w;
extern s16 Item_icon_h;
extern s16 Item_icon_x;
extern s16 Item_icon_y;

s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 getClut(s32 arg0, s32 arg1);
void setPolyFT4(void *arg0);

/**
 * Builds the item-icon primitives in the 0x8019C000 buffer: two sprites with the icon clut, then, when
 * showFlag is set, two 4-point polygons with the icon tpage plus eight sprite pairs whose UVs and
 * sizes come from the four parallel icon tables. Finishes by setting the icon display position/size
 * globals.
 */
void initItemIconPrims(s32 arg0) {
    u8 *p;
    
    s32 base_b1;
    s32 i;
    s32 v3;
    s32 __repair_v4_1;
    s32 v5;
s32 __repair_phase_v5;
    s32 flag;
    s32 c70;
    s32 clen;

    flag = arg0;
    __repair_phase_v5 = 0x8019C000;
    v5 = 2;
    i = 2;
    __repair_v4_1 = 4;
    v3 = 0x80;
    p = (u8 *)0x8019C20E;
loop1:
    i--;
    *(u8 *)(p - 0xB) = __repair_v4_1;
    *(u8 *)(p - 0xA) = v3; *(u8 *)(p - 9) = v3; *(u8 *)(p - 8) = v3; *(u8 *)(p - 7) = 0x66;
    *(u8 *)(p - 2) = 0;
    *(u8 *)(p - 1) = 0;
    *(s16 *)(p + 2) = 0x70;
    *(s16 *)(p + 4) = 0x48;
    *(s16 *)p = getClut(0, 0x1E8);
    p += 0x14;
    if (i != 0) {
        goto loop1;
    }
    __repair_v4_1 = 0x8019C228;
    if (flag != 0) {
        c70 = 0x70;
        v3 = 0x48;
        i = 0x80;
        p = (u8 *)(__repair_phase_v5 + 0x16);
loop2:
        setPolyFT4((void *)__repair_phase_v5);
        *(u8 *)(p - 0xF) |= 2;
        *(u8 *)(p - 0xA) = 0;
        *(u8 *)(p - 9) = 0;
        *(u8 *)(p - 2) = c70;
        *(u8 *)(p - 1) = 0;
        *(u8 *)(p + 6) = 0;
        *(u8 *)(p + 7) = v3;
        *(u8 *)(p + 0xE) = c70;
        *(u8 *)(p + 0xF) = v3;
        *(u8 *)(p - 0x12) = i;
        *(u8 *)(p - 0x11) = i;
        *(u8 *)(p - 0x10) = i;
        *(s16 *)(p - 8) = getClut(0, 0x1E8);
        __repair_phase_v5 += 0x28;
        *(s16 *)p = getTPage(1, 0, 0x1C0, 0x100);
        p += 0x28;
        v5--;
        if (v5 != 0) {
            goto loop2;
        }
        clen = 4;
        v5 = 0x64;
        v3 = 0x80;
        base_b1 = 0x20;
do {
        base_b1 -= 4;
        i = 2;
        p = (u8 *)(__repair_v4_1 + 0xE);
loop3i:
        *(u8 *)(p - 0xB) = clen;
        *(u8 *)(p - 7) = v5;
        *(u8 *)(p - 0xA) = v3;
        *(u8 *)(p - 9) = v3;
        *(u8 *)(p - 8) = v3;
        *(u8 *)(p - 2) = gItemIconSprtTable[base_b1];
        *(u8 *)(p - 1) = D_800AB19D[base_b1];
        *(s16 *)(p + 2) = D_800AB19E[base_b1];
        *(s16 *)(p + 4) = D_800AB19F[base_b1];
        *(s16 *)p = getClut(0, 0x1E4);
        p += 0x14;
        __repair_v4_1 += 0x14;
        i--;
        if (i != 0) {
            goto loop3i;
        }
        } while (base_b1 != 0);
        Item_icon_x = 0x10;
        Item_icon_y = 0xA;
        Item_icon_w = 0x70;
        Item_icon_h = 0x48;
        gItemIconTimer = 0;
    }
}
