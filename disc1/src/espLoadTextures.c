s32 getTPage(s32, s32, s32, s32);
s32 getClut(s32, s32);
void DrawSync(s32);
s32 OpenTIM(s32);
s32 ReadTIM(s32);
s32 LoadImage(s32, s32);
extern void *pEspdt[];
extern u8 espEffectIds[];

/* Working state for one TIM upload: ReadTIM fills the TIM_IMAGE part (mode,
 * CLUT rect/data, image rect/data); timAddr keeps the eight TIM addresses. */
typedef struct {
    s32 mode;
    s32 *clutRect;
    s32 *clutData;
    s32 *imageRect;
    s32 *imageData;
    s32 unk20;
    s32 timAddr[8];
} EspTimWork;

/**
 * Loads the TIM textures of the dynamically allocated ESP effects into VRAM
 * and patches each effect's data header with the resulting CLUT and texture
 * page, shifting the sprite V coordinates by the page row the image landed on.
 * ofs points past a table of TIM offsets, base is the address they are relative to.
 */
void espLoadTextures(s32 *ofs, s32 base) {
    EspTimWork tim;
    s32 *ofsP;
    s32 *addrP;
    u8 *sprVp;
    s32 imageY;
    s32 clutY;
    s32 pageX;
    u32 i;
    u8 *idP;
    s32 tmp;
    void *espData;
    s32 *timP;

    ofsP = ofs;
    i = 0;
    addrP = (s32 *)&tim;
    do {
        ofsP -= 1;
        i += 1;
        tmp = base + *ofsP;
        addrP[6] = tmp;
        addrP += 1;
    } while (i < 8U);

    pageX = 0xF;
    imageY = 0;
    clutY = 0x1E0;
    i = 0;
    timP = (s32 *)&tim;
    idP = &espEffectIds[8];

    while (i < 8U) {
        if (*idP == 0xFF) {
            break;
        }
        OpenTIM(timP[i + 6]);
        ReadTIM((s32)timP);
        if ((u32)(imageY + *(s16 *)((u8 *)tim.imageRect + 6)) >= 0x101U) {
            pageX -= 1;
            imageY = 0;
        }
        *(s32 *)tim.imageRect = (imageY << 0x10) + (pageX << 6);
        LoadImage((s32)tim.imageRect, (s32)tim.imageData);
        DrawSync(0);
        if (tim.clutData != 0) {
            *tim.clutRect = (clutY << 0x10) + 0x120;
            LoadImage((s32)tim.clutRect, (s32)tim.clutData);
            DrawSync(0);
        }
        espData = pEspdt[*idP];
        *(s16 *)((u8 *)espData + 4) = getClut(0x120, clutY);
        *(s8 *)((u8 *)espData + 6) = getTPage(0, 0, *(s16 *)tim.imageRect, *((s16 *)tim.imageRect + 1));
        tmp = *(u16 *)((u8 *)espData + 2);
        sprVp = (u8 *)((*(u16 *)espData * 8) + (s32)espData + 9);
        do {
            tmp -= 1;
            *sprVp += imageY;
            sprVp += 4;
        } while (tmp != 0);
        idP += 1;
        i += 1;
        imageY += *(s16 *)((u8 *)tim.imageRect + 6);
        clutY += *(s16 *)((u8 *)tim.clutRect + 6);
    }
}
