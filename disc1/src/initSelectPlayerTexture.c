typedef struct { s16 x, y; s16 w, h; } RECT;
typedef struct {
    u32 mode;
    RECT *crect;
    u32 *caddr;
    RECT *prect;
    u32 *paddr;
} TIM_IMAGE;
typedef struct {
    u8 pad00[0x104];
    u8 tpage;
    u8 clut;
} SelectPlayerWorkView;

void DrawSync(s32);
s32 OpenTIM(s32);
TIM_IMAGE *ReadTIM(TIM_IMAGE *);
void CdRead(u16, s32 *, s32, void *);
void LoadImage(RECT *, u32 *);
extern s32 gMemCardSearchPattern;
extern s8 gSelectMenuState;
extern u8 checkMemoryCard[];

/**
 * Loads the select-screen player model's texture TIM from CD and uploads its
 * pixel data and CLUT to VRAM, positioning both rectangles from the Tpage and
 * Clut stored in the player work struct.
 */
void initSelectPlayerTexture(SelectPlayerWorkView *pEm, s32 *pFile) {
    TIM_IMAGE timImage;
    TIM_IMAGE *pTim;

    /* file id comes from a u16 table indexed by the current select-menu state */
    CdRead(*(u16 *)(&checkMemoryCard[0x98 + gSelectMenuState * 2]), pFile, 0, &gMemCardSearchPattern);
    OpenTIM((s32)pFile + *(s32 *)((u8 *)pFile + *pFile + 0xC));
    pTim = ReadTIM(&timImage);

    pTim->prect->x = (pEm->tpage << 6) - 0x39C;
    pTim->prect->y = 0xE0;
    pTim->prect->w = 0x1C;
    pTim->prect->h = 0x20;
    LoadImage(pTim->prect, pTim->paddr);
    DrawSync(0);

    pTim->crect->x = 0xF0;
    pTim->crect->y = pEm->clut + 0x1E1;
    pTim->crect->w = 0x10;
    LoadImage(pTim->crect, pTim->caddr);
    DrawSync(0);
}
