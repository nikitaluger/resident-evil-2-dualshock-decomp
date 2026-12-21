typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} CcRectView;

typedef struct {
    u8 flags;
    u8 waitCount;
    u8 waitTime;
    u8 frameCount;
    u16 srcX;
    u16 srcY;
    u8 pad8[0x30];
    CcRectView dstRect[2];
    void *pModel;
} CcPartView;

typedef struct {
    CcPartView parts[30];
    u8 pad[3];
    u8 texturePage;
} CcWorkView;

typedef struct {
    u8 pad[0x104];
    u8 Tpage;
} ObjModelTpageView;

extern CcWorkView gCcWork;

/**
 * Starts the texture animation of one CC part when its model's texture page
 * changes: caches the page, resets the part's frame counters, derives the
 * source position from the page's VRAM coordinates and sizes both
 * double-buffer destination rectangles to a 32x64 texture cell.
 */
void setCcTexturePage(u32 partIndex, CcPartView *pPartArg) {
    u32 i;
    ObjModelTpageView *pModel;
    CcPartView *pPart;
    CcRectView *pRect;

    pModel = (ObjModelTpageView *) pPartArg->pModel;
    if (gCcWork.texturePage == pModel->Tpage) {
        return;
    }
    pPart = &gCcWork.parts[partIndex];
    gCcWork.texturePage = pModel->Tpage;
    pPart->frameCount++;
    pPart->waitCount = pPart->waitTime;
    pPart->srcX = (u16) ((pModel->Tpage & 0xF) << 6);
    pPart->srcY = (u16) ((pModel->Tpage >> 4) << 8);
    for (i = 0; i < 2; i++) {
        pRect = &pPart->dstRect[i];
        pRect->w = 0x20;
        pRect->h = 0x40;
    }
}
