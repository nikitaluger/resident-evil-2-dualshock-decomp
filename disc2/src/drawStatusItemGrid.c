/* identical to func_800743F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};
extern u8 gDrawBufferId[];
extern s16 g_fileGridX;
extern s16 g_fileGridY;
extern u16 g_fileSlotPosX[][2];
extern u16 g_fileSlotPosY[][2];
extern u8 D_800D69C8[];
extern u8 D_800D6AB8[];
s32 computeClut(s32 arg0, s32 arg1);
void addPrimitive(u32 *arg0, struct SPRT *arg1);

/**
 * Draws the item-slot grid of the status/file screen. For the active display environment it fills
 * the eight slot sprites from the slot coordinate table, colours the selected slot (red or white
 * depending on its state) and dims unavailable ones, then adds the surrounding frame primitives to
 * the ordering table.
 */
void drawStatusItemGrid(void) {
    register struct SPRT *sp;
    register u32 count;
    s32 gridX;
    s32 gridY;
    u32 *ot;
    u8 *temp_x;
    register u8 *temp_v0p;
    s32 var_s0;
    s32 var_s1_2;
    u8 *slotBase;
    u8 *var_s1;
    u8 *temp_a1;
    s32 temp_s4;
    s32 temp_s5;

    sp = (struct SPRT *)0x8019B800;
    count = 8;
    gridX = g_fileGridX;
    gridY = g_fileGridY;
    ot = (u32 *)(((&gDrawBufferId[0]) - 0x23F0) + (gDrawBufferId[0] << 5));
    if (gDrawBufferId[0] != 0) {
        sp++;
    }
    do {
        count -= 1;
        sp->x = (s16)(g_fileSlotPosX[count][0] + gridX);
        sp->y = (s16)(g_fileSlotPosY[count][0] + gridY);
        addPrimitive(ot, sp);
        sp += 2;
    } while (count >= 5U);
    addPrimitive(ot, (struct SPRT *)((gDrawBufferId[0] * 0xC) + D_800D69C8));
    slotBase = D_800D69C8 - 0xE10;
    do {
        count -= 1;
        if (slotBase[0] != 0) {
            sp->r0 = 0x28;
            sp->g0 = 0x28;
            sp->b0 = 0x28;
        } else {
            if (slotBase[-2] == count) {
                if (slotBase[-0xF] >= 3U) {
                    sp->r0 = 0x80;
                    sp->g0 = 0x40;
                    sp->b0 = 0x40;
                } else {
                    sp->r0 = 0x80;
                    sp->g0 = 0x80;
                    sp->b0 = 0x80;
                }
            } else {
                sp->r0 = 0x28;
                sp->g0 = 0x28;
                sp->b0 = 0x28;
            }
        }
        sp->x = (s16)(g_fileSlotPosX[count][0] + gridX);
        sp->y = (s16)(g_fileSlotPosY[count][0] + gridY);
        sp->clut = (u16)computeClut(0x100, 0x1F0);
        addPrimitive(ot, sp);
        sp += 2;
    } while (count != 0);
    addPrimitive(ot, (struct SPRT *)((gDrawBufferId[0] * 0xC) + D_800D6AB8));
}
