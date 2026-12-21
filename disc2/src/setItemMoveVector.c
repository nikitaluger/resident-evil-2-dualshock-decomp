/* identical to setItemMoveVector in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_statusScreenWork[];
extern s8 D_800D5BC4;
extern s8 D_800D5BC8;
extern u8 g_itemCursorBySlot[];

/**
 * Sets one half of the item-screen move vector: depending on sel it updates
 * D_800D5BC4/g_statusScreenWork[0x1D] or D_800D5BC8/g_statusScreenWork[0x21], deriving the signed step from the
 * per-item table entry and the parities of the two cursor indices.
 */
void setItemMoveVector(u32 sel) {
    u8 *pStatus;
    u32 val;
    u32 idx;

    pStatus = g_statusScreenWork;
    idx = sel;
    if (idx) {
        idx = pStatus[0xD];
        val = g_itemCursorBySlot[idx * 4];
        if (pStatus[0xC] & 1) {
            if (val) {
                D_800D5BC4 = -2;
            } else if (!(idx & 1)) {
                D_800D5BC4 = -4;
            } else {
                D_800D5BC4 = 0;
            }
        } else {
            if (val) {
                D_800D5BC4 = 2;
            } else if (idx & 1) {
                D_800D5BC4 = 4;
            } else {
                D_800D5BC4 = 0;
            }
        }
        val = pStatus[0xC];
        idx = pStatus[0xD];
        do { } while (0);
        val = ((idx >> 1) - (val >> 1)) * 3;
        pStatus[0x1D] = (s8) val;
    } else {
        val = g_itemCursorBySlot[pStatus[0xC] * 4];
        if (pStatus[0xC] & 1) {
            if (val) {
                if (pStatus[0xD] & 1) {
                    D_800D5BC8 = -2;
                } else {
                    D_800D5BC8 = 2;
                }
            } else {
                if (pStatus[0xD] & 1) {
                    D_800D5BC8 = 0;
                } else {
                    D_800D5BC8 = 4;
                }
            }
        } else {
            if (val) {
                if (pStatus[0xD] & 1) {
                    D_800D5BC8 = -2;
                } else {
                    D_800D5BC8 = 2;
                }
            } else {
                if (pStatus[0xD] & 1) {
                    D_800D5BC8 = -4;
                } else {
                    D_800D5BC8 = 0;
                }
            }
        }
        idx = pStatus[0xC];
        val = pStatus[0xD];
        pStatus[0x21] = (s8) (((idx >> 1) - (val >> 1)) * 3);
    }
}
