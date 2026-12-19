extern u8 gStatus[];
extern s8 gStatusMoveX0;
extern s8 gStatusMoveX1;
extern u8 gItemSlotSize[];

/**
 * Sets up the per-frame movement of one item icon while it slides between inventory slots on the item
 * status screen. The X speed comes from the slot parity and the item's slot-size code (so one- and
 * two-slot items stay aligned), the Y speed is three per row of slot separation, and the status screen
 * main loop accumulates them into the icon positions for ten frames.
 */
void setItemMoveVector(u32 iconIndex) {
    u8 *status;
    u32 size;
    u32 slot;

    status = gStatus;
    slot = iconIndex;
    if (slot) {
        slot = status[0xD];
        size = gItemSlotSize[slot * 4];
        if (status[0xC] & 1) {
            if (size) {
                gStatusMoveX0 = -2;
            } else if (!(slot & 1)) {
                gStatusMoveX0 = -4;
            } else {
                gStatusMoveX0 = 0;
            }
        } else {
            if (size) {
                gStatusMoveX0 = 2;
            } else if (slot & 1) {
                gStatusMoveX0 = 4;
            } else {
                gStatusMoveX0 = 0;
            }
        }
        size = status[0xC];
        slot = status[0xD];
        do { } while (0);
        size = ((slot >> 1) - (size >> 1)) * 3;
        status[0x1D] = (s8) size;
    } else {
        size = gItemSlotSize[status[0xC] * 4];
        if (status[0xC] & 1) {
            if (size) {
                if (status[0xD] & 1) {
                    gStatusMoveX1 = -2;
                } else {
                    gStatusMoveX1 = 2;
                }
            } else {
                if (status[0xD] & 1) {
                    gStatusMoveX1 = 0;
                } else {
                    gStatusMoveX1 = 4;
                }
            }
        } else {
            if (size) {
                if (status[0xD] & 1) {
                    gStatusMoveX1 = -2;
                } else {
                    gStatusMoveX1 = 2;
                }
            } else {
                if (status[0xD] & 1) {
                    gStatusMoveX1 = -4;
                } else {
                    gStatusMoveX1 = 0;
                }
            }
        }
        slot = status[0xC];
        size = status[0xD];
        status[0x21] = (s8) (((slot >> 1) - (size >> 1)) * 3);
    }
}
