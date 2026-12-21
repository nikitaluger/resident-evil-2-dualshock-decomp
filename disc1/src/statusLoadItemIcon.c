struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void LoadImage(struct RECT *rect, u32 *data_addr);
void DrawSync(s32 arg0);

/**
 * Uploads the sprite for one item icon into VRAM.
 *
 * Item icons sit in a 3-column grid of 20x30 cells inside the item-icon
 * texture page, so the icon number selects the cell's texture coordinates.
 * The image is transferred from imageData and the function then waits for the
 * GPU to finish the transfer.
 */
void statusLoadItemIcon(u32 iconNo, u32 *imageData) {
    struct RECT iconRect;

    iconRect.w = 0x14;
    iconRect.h = 0x1E;
    iconRect.x = (s16)(((iconNo % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    iconRect.y = (iconNo / 3) * 0x1E + 0x100;
    LoadImage(&iconRect, imageData);
    DrawSync(0);
}
