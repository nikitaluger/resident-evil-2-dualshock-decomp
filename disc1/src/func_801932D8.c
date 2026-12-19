void CdRead(s32, s32, s32, void *);
void bgSetMode(s32, s32);
void func_8002C1A0(s32, s32, s32, s32);
void func_8002C2B0(s32, s32, s32, s32);
void func_8002C324(s32);
void loadCoreSoundVab(s32, s32);
void Mapping_tim(s32);
void initTitleSprites(void);
extern s32 gSystemFlg;
extern s16 D_800CFBF0;
extern s8 gMainVloop;
extern s8 D_800DFD57;
extern u8 D_80190080[];
extern u8 D_8019008C[];
extern u8 D_80190098[];
extern u8 D_801900A4[];
extern u8 gTitleWork[];

void func_801932D8(void) {
    u8 *p = gTitleWork;

    gMainVloop = 0;
    if (gSystemFlg & 1) {
        loadCoreSoundVab(0x13, 0);
        CdRead(0xE7, 0x8011A000, 0, D_80190080);
    } else {
        loadCoreSoundVab(0x12, 0);
        CdRead(0xD1, 0x8011A000, 0, D_8019008C);
    }
    D_800CFBF0 = 0x1C0B;
    Mapping_tim(0x8011A000);
    D_800DFD57 = 1;
    func_8002C1A0(0x203, 0, 7, 0);
    func_8002C2B0(3, 0x7C00, 0, 0);
    if (gSystemFlg & 1) {
        CdRead(0xE4, 0x80198000, 0, D_80190098);
    } else {
        CdRead(0xE3, 0x80198000, 0, D_801900A4);
    }
    initTitleSprites();
    p[9] = 2;
    *(s16 *)(p + 0x18) = 0xF0;
    *(s16 *)(p + 0x3C) = 0;
    *(s16 *)(p + 0x3E) = 0;
    *(s16 *)(p + 0x40) = 0;
    p[7] = 0;
    *(s16 *)(p + 0x14) = 0;
    *(s16 *)(p + 0x12) = 0;
    p[8] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[11] = 0;
    p[12] = 0;
    *(s16 *)(p + 0x16) = 0;
    *(s32 *)(p + 0x1C) = -1;
    p[0]++;
    bgSetMode(0, 0);
    func_8002C324(0);
}
